/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_coder_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:04:55 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/20 06:30:03 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	get_dgls_safe(t_coder *coder);
static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder);
static void	lock_dgls_ascending(t_dongle *left, t_dongle *right);
static void	release_dgls_safe(t_coder *coder);

void	*coder_routine(void *arg)
{
	t_coder		*coder;

	coder = (t_coder *)arg;
	while (!check_flag_stop_safe(coder->table))
	{
		if (!enqueue_request(coder) || !get_dgls_safe(coder))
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
		release_dgls_safe(coder);
		if (!run_debug(DEBUG, coder->table, coder->id)
			|| !run_refactor(REFACTOR, coder->table, coder->id))
			return (NULL);
	}
	return (NULL);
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

static void	lock_dgls_ascending(t_dongle *left, t_dongle *right)
{
	if (left->id < right->id)
	{
		pthread_mutex_lock(&left->mtx_dgl);
		pthread_mutex_lock(&right->mtx_dgl);
	}
	else
	{
		pthread_mutex_lock(&right->mtx_dgl);
		pthread_mutex_lock(&left->mtx_dgl);
	}
	return ;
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

static void	release_dgls_safe(t_coder *coder)
{
	long long	ready_at;

	ready_at = get_diff_ms(coder->table->start_time)
		+ (long long)coder->table->args->dongle_cooldown;
	// pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
	// pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	lock_dgls_ascending(coder->dgl_left, coder->dgl_right);
	coder->dgl_left->ready_at = ready_at;
	coder->dgl_right->ready_at = ready_at;
	coder->dgl_left->is_used = false;
	coder->dgl_right->is_used = false;
	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return ;
}
