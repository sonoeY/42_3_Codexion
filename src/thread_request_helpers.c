/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_request_helpers.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 00:50:06 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/27 21:41:42 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	is_swap_need(t_request parent, t_request request);

//  enqueue, clear
bool	enqueue_request(t_coder *coder)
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
	if (!(push_request_safe(coder->dgl_left, request, is_edf))
		|| !(push_request_safe(coder->dgl_right, request, is_edf)))
		return (false);
	return (true);
}

void	clear_queue_safe(t_dongle *dongle, t_coder *coder)
{
	int	i;

	i = 1;
	pthread_mutex_lock(&dongle->mtx_dgl);
	while (0 < dongle->heap.size)
	{
		if (dongle->heap.queue[dongle->heap.size - i].coder == coder)
		{
			dongle->heap.queue[dongle->heap.size - i].coder = NULL;
			dongle->heap.queue[dongle->heap.size - i].deadline = 0;
			dongle->heap.size -= i;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&dongle->mtx_dgl);
}

// direct operations for queue
bool	push_request_safe(t_dongle *dongle, t_request request, bool is_edf)
{
	t_request	parent;

	pthread_mutex_lock(&dongle->mtx_dgl);
	if (dongle->heap.size >= 2)
	{
		pthread_mutex_unlock(&dongle->mtx_dgl);
		return (false);
	}
	dongle->heap.queue[dongle->heap.size] = request;
	parent = dongle->heap.queue[(dongle->heap.size - 1) / 2];
	if (dongle->heap.size == 1 && is_edf && is_swap_need(parent, request))
	{
		dongle->heap.queue[(dongle->heap.size - 1) / 2] = request;
		dongle->heap.queue[dongle->heap.size] = parent;
	}
	dongle->heap.size++;
	if (dongle->heap.size == 2
		&& dongle->heap.queue[0].coder == dongle->heap.queue[1].coder)
	{
		pthread_mutex_unlock(&dongle->mtx_dgl);
		return (false);
	}
	pthread_mutex_unlock(&dongle->mtx_dgl);
	return (true);
}

static bool	is_swap_need(t_request parent, t_request request)
{
	if (parent.deadline > request.deadline)
		return (true);
	else if (parent.deadline == request.deadline
		&& parent.coder->id > request.coder->id)
		return (true);
	else
		return (false);
}

void	remove_request(t_heap *heap, t_coder *coder)
{
	heap->size--;
	if (heap->size == 1 && heap->queue[0].coder == coder)
	{
		heap->queue[0].coder = heap->queue[1].coder;
		heap->queue[0].deadline = heap->queue[1].deadline;
	}
	heap->queue[heap->size].coder = NULL;
	heap->queue[heap->size].deadline = 0;
}
