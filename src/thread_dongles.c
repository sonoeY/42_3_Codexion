/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_dongles.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:04:55 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/19 02:03:59 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*static void	lock_pair(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->dgl_left;
	second = coder->dgl_right;
	if (first->id > second->id)
	{
		first = coder->dgl_right;
		second = coder->dgl_left;
	}
	pthread_mutex_lock(&first->mtx_dgl);
	pthread_mutex_lock(&second->mtx_dgl);
}

static void	enqueue_pair(t_coder *coder)
{
	t_request	request;
	bool		edf;

	edf = (strcmp(coder->table->args->scheduler, "edf") == 0);
	request.coder = coder;
	request.deadline = coder->last_compile_start
		+ coder->table->args->time_to_burnout;
	queue_request(&coder->dgl_left->heap, request, edf);
	queue_request(&coder->dgl_right->heap, request, edf);
}

static bool	try_acquire(t_coder *coder)
{
	t_dongle	*left;
	t_dongle	*right;
	long long	now;

	left = coder->dgl_left;
	right = coder->dgl_right;
	now = get_diff_ms(coder->table->start_time);
	if (left->is_used || right->is_used
		|| now < left->ready_at || now < right->ready_at
		|| left->heap.queue[0].coder != coder
		|| right->heap.queue[0].coder != coder)
		return (false);
	left->is_used = true;
	right->is_used = true;
	return (true);
}

bool	acquire_dongles(t_coder *coder)
{
	bool	acquired;
	bool	stopped;

	lock_pair(coder);
	enqueue_pair(coder);
	while (true)
	{
		stopped = check_flag_stop_safe(coder->table);
		acquired = !stopped && try_acquire(coder);
		if (stopped || acquired)
		{
			remove_request(&coder->dgl_left->heap, coder);
			remove_request(&coder->dgl_right->heap, coder);
		}
		pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
		pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		if (stopped || acquired)
			return (acquired);
		usleep(1000);
		lock_pair(coder);
	}
}*/

// void	release_dongles(t_coder *coder)
// {
// 	long long	ready_at;

// 	lock_pair(coder);
// 	ready_at = get_diff_ms(coder->table->start_time)
// 		+ coder->table->args->dongle_cooldown;
// 	coder->dgl_left->ready_at = ready_at;
// 	coder->dgl_right->ready_at = ready_at;
// 	coder->dgl_left->is_used = false;
// 	coder->dgl_right->is_used = false;
// 	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
// 	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
// }
