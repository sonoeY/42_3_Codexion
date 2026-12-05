/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routine_coders.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:04:55 by soyamagu          #+#    #+#             */
/*   Updated: 2026/12/05 20:15:40 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	enqueue_req_safe(t_coder *coder);
static bool	get_dgls_safe(t_coder *coder);
static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder);
static void	release_dgls_safe(t_coder *coder);

// coder routine
void	*coder_routine(void *arg)
{
	t_coder		*coder;

	coder = (t_coder *)arg;
	if (!wait_for_start(coder->table))
		return (NULL);
	if (coder->id % 2 == 0)
		usleep(1000);
	while (!check_flag_stop_safe(coder->table))
	{
		if (!enqueue_req_safe(coder) || !get_dgls_safe(coder))
		{
			clear_queue_safe(coder->dgl_left, coder);
			clear_queue_safe(coder->dgl_right, coder);
			break ;
		}
		if (print_log_safe(GET_DONGLE, coder->table, coder->id) != SUCCESS
			|| print_log_safe(GET_DONGLE, coder->table, coder->id) != SUCCESS
			|| !run_compile(coder, COMPILE, coder->table, coder->id))
			break ;
		release_dgls_safe(coder);
		if (!run_debug(DEBUG, coder->table, coder->id)
			|| !run_refactor(REFACTOR, coder->table, coder->id))
			break ;
	}
	return (NULL);
}

// enqueue coder(push request) both right and left dongle's queue
static bool	enqueue_req_safe(t_coder *coder)
{
	t_request	request;
	bool		is_edf;
	long long	burnout;

	if (check_flag_stop_safe(coder->table))
		return (false);
	is_edf = false;
	burnout = coder->table->args->time_to_burnout;
	if (strcmp(coder->table->args->scheduler, "edf") == 0)
		is_edf = true;
	request.coder = coder;
	request.deadline = coder->last_compile_start + burnout;
	lock_dgls_ascending(coder->dgl_left, coder->dgl_right);
	if (!can_enqueue_request(coder, coder->dgl_left)
		|| !can_enqueue_request(coder, coder->dgl_right))
	{
		pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
		pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		return (false);
	}
	push_request(coder->dgl_left, request, is_edf);
	push_request(coder->dgl_right, request, is_edf);
	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return (true);
}

static bool	get_dgls_safe(t_coder *coder)
{
	if (check_flag_stop_safe(coder->table))
		return (false);
	while (!check_flag_stop_safe(coder->table))
	{
		lock_dgls_ascending(coder->dgl_left, coder->dgl_right);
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

// check dongle is under available condition
static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder)
{
	long long	start_ms;

	start_ms = coder->table->start_ms;
	if (dgl_l->is_used || dgl_r->is_used)
		return (false);
	if (get_diff_ms(start_ms) < dgl_l->ready_at
		|| get_diff_ms(start_ms) < dgl_r->ready_at)
		return (false);
	if (dgl_l->heap.queue[0].coder != coder
		|| dgl_r->heap.queue[0].coder != coder)
		return (false);
	return (true);
}

static void	release_dgls_safe(t_coder *coder)
{
	long long	ready_at;

	lock_dgls_ascending(coder->dgl_left, coder->dgl_right);
	coder->dgl_left->is_used = false;
	coder->dgl_right->is_used = false;
	ready_at = get_diff_ms(coder->table->start_ms)
		+ coder->table->args->dongle_cooldown;
	coder->dgl_left->ready_at = ready_at;
	coder->dgl_right->ready_at = ready_at;
	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return ;
}
