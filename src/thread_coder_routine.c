/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_coder_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:04:55 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/19 22:37:53 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	get_dgl_safe(t_coder *coder);
static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder);
static void	release_dgl_safe(t_coder *coder);

void	*solo_routine(void *arg)
{
	t_coder		*coder;

	coder = (t_coder *)arg;
	if (check_flag_stop_safe(coder->table))
		return (NULL);
	pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	coder->dgl_right->is_used = true;
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	if (print_log_safe(GET_DONGLE, coder->table, coder->id) == SUCCESS)
	{
		while (!check_flag_stop_safe(coder->table))
			usleep(1000);
	}
	pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	coder->dgl_right->is_used = false;
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return (NULL);
}

bool	is_dup_req(t_heap heap)
{
	if (heap.queue[0].coder == heap.queue[1].coder)
		return (false);
	return (true);
}

bool	push_request_safe(t_dongle *dongle, t_request request, bool is_edf)
{
	t_request	parent;
	int			parent_i;

	if (dongle->heap.size >= 2)
		return (false);
	pthread_mutex_lock(&dongle->mtx_dgl);
	if (dongle->heap.size == 1 && is_edf)
	{
		parent_i = (dongle->heap.size - 1) / 2;
		parent = dongle->heap.queue[parent_i];
		// if deadline same -> which request should I put in the head
		if (request.deadline < parent.deadline)
		{
			dongle->heap.queue[parent_i] = request;
			dongle->heap.queue[dongle->heap.size] = parent;
		}
	}
	else
		dongle->heap.queue[dongle->heap.size] = request;
	dongle->heap.size++;
	if (dongle->heap.size == 2 && !is_dup_req(dongle->heap))
		return (false);
	pthread_mutex_unlock(&dongle->mtx_dgl);
	return (true);
}

void	remove_request(t_heap *heap, t_coder *coder)
{
	heap->size--;
	if (heap->size == 1 && heap->queue[0].coder == coder)
		heap->queue[0].coder = heap->queue[1].coder;
	heap->queue[heap->size].coder = NULL;
	heap->queue[heap->size].deadline = 0;
}

bool	enqueue_request(t_coder *coder)
{
	t_request	request;
	bool		is_edf;
	long long	burnout;

	if (check_flag_stop_safe(coder->table))
		return (false);
	is_edf = false;
	burnout = (long long)coder->table->args->time_to_burnout;
	if (strcmp(coder->table->args->scheduler, "edf") == 0)
		is_edf = true;
	request.coder = coder;
	request.deadline = coder->last_compile_start + burnout;
	if (!(push_request_safe(coder->dgl_left, request, is_edf))
		|| !(push_request_safe(coder->dgl_right, request, is_edf)))
		return (false);
	return (true);
}

void	clear_queue_safe(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mtx_dgl);
	while (0 < dongle->heap.size)
	{
		dongle->heap.size--;
		dongle->heap.queue[dongle->heap.size].coder = NULL;
		dongle->heap.queue[dongle->heap.size].deadline = 0;
	}
	pthread_mutex_unlock(&dongle->mtx_dgl);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;

	coder = (t_coder *)arg;
	while (!check_flag_stop_safe(coder->table))
	{
		// lock_dgl_pair(coder);
		if (!enqueue_request(coder) || !get_dgl_safe(coder))
		{
			clear_queue_safe(coder->dgl_left);
			clear_queue_safe(coder->dgl_right);
			return (NULL);
		}
		if (print_log_safe(GET_DONGLE, coder->table, coder->id) != SUCCESS
			|| print_log_safe(GET_DONGLE, coder->table, coder->id) != SUCCESS)
			return (NULL);
		if (!run_compile(coder, COMPILE, coder->table, coder->id))
			return (NULL);
		release_dgl_safe(coder);
		if (!run_debug(DEBUG, coder->table, coder->id)
			|| !run_refactor(REFACTOR, coder->table, coder->id))
			return (NULL);
	}
	return (NULL);
}

static bool	get_dgl_safe(t_coder *coder)
{
	if (check_flag_stop_safe(coder->table))
		return (false);
	while (!check_flag_stop_safe(coder->table))
	{
		pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
		pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
		if (is_dgl_available(coder->dgl_left, coder->dgl_right, coder))
		{
			coder->dgl_left->is_used = true;
			coder->dgl_right->is_used = true;
			remove_request(&coder->dgl_left->heap, coder);
			remove_request(&coder->dgl_right->heap, coder);
			pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
			pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
			return (true);
		}
		pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
		pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		usleep(1000);
	}
	return (false);
}

static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder)
{
	long long	time_st;

	time_st = coder->table->start_time;
	if (dgl_l->is_used || dgl_r->is_used)
		return (false);
	if (get_diff_ms(time_st) < dgl_l->ready_at
		|| get_diff_ms(time_st) < dgl_r->ready_at)
		return (false);
	if (dgl_l->heap.queue[0].coder != coder
		|| dgl_r->heap.queue[0].coder != coder)
		return (false);
	return (true);
}

static void	release_dgl_safe(t_coder *coder)
{
	long long	ready_at;

	ready_at = get_diff_ms(coder->table->start_time)
		+ (long long)coder->table->args->dongle_cooldown;
	pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
	pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	coder->dgl_left->ready_at = ready_at;
	coder->dgl_right->ready_at = ready_at;
	coder->dgl_left->is_used = false;
	coder->dgl_right->is_used = false;
	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return ;
}

/////////////////////

// void	*coder_routine(void *arg)
// {
// 	t_coder	*coder;
// 	bool	compiled;

// 	coder = arg;
// 	while (!check_flag_stop_safe(coder->table))
// 	{
// 		if (!acquire_dongles(coder))
// 			return (NULL);
// 		compiled = false;
// 		if (print_log_safe(GET_DONGLE, coder->table, coder->id) == SUCCESS
// 			&& print_log_safe(GET_DONGLE, coder->table, coder->id) == SUCCESS)
// 			compiled = run_compile(coder, COMPILE, coder->table, coder->id);
// 		release_dongles(coder);
// 		if (!compiled || !run_debug(DEBUG, coder->table, coder->id)
// 			|| !run_refactor(REFACTOR, coder->table, coder->id))
// 			return (NULL);
// 	}
// 	return (NULL);
// }
