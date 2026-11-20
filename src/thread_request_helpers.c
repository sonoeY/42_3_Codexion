/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_request_helpers.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 00:50:06 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/20 20:52:05 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	is_dup_req(t_heap heap);

//  enqueue, clear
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

// direct operations for queue
bool	push_request_safe(t_dongle *dongle, t_request request, bool is_edf)
{
	t_request	parent;
	int			parent_i;

	pthread_mutex_lock(&dongle->mtx_dgl);
	if (dongle->heap.size >= 2)
	{
		pthread_mutex_unlock(&dongle->mtx_dgl);
		return (false);
	}
	if (dongle->heap.size == 1 && is_edf)
	{
		parent_i = (dongle->heap.size - 1) / 2;
		parent = dongle->heap.queue[parent_i];
		if (parent.deadline > request.deadline) // if deadline same -> which request should I put in the head
		{
			dongle->heap.queue[parent_i] = request;
			dongle->heap.queue[dongle->heap.size] = parent;
		}
	}
	else
		dongle->heap.queue[dongle->heap.size] = request;
	dongle->heap.size++;
	if (dongle->heap.size == 2 && is_dup_req(dongle->heap))
	{
		pthread_mutex_unlock(&dongle->mtx_dgl);
		return (false);
	}
	pthread_mutex_unlock(&dongle->mtx_dgl);
	return (true);
}

static bool	is_dup_req(t_heap heap)
{
	if (heap.queue[0].coder == heap.queue[1].coder)
		return (true);
	return (false);
}

void	remove_request(t_heap *heap, t_coder *coder)
{
	heap->size--;
	if (heap->size == 1 && heap->queue[0].coder == coder)
		heap->queue[0].coder = heap->queue[1].coder;
	heap->queue[heap->size].coder = NULL;
	heap->queue[heap->size].deadline = 0;
}
