/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routine_request.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 00:50:06 by soyamagu          #+#    #+#             */
/*   Updated: 2026/12/05 19:52:14 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	is_swap_need(t_request parent, t_request request);

// check that coder can euqueue
bool	can_enqueue_request(t_coder *coder, t_dongle *dgl)
{
	if (dgl->heap.size >= 2)
		return (false);
	if (dgl->heap.size == 1 && dgl->heap.queue[0].coder == coder)
		return (false);
	return (true);
}

// direct operations for queue
void	push_request(t_dongle *dongle, t_request request, bool is_edf)
{
	t_request	parent;

	dongle->heap.queue[dongle->heap.size] = request;
	parent = dongle->heap.queue[(dongle->heap.size - 1) / 2];
	if (dongle->heap.size == 1 && is_edf && is_swap_need(parent, request))
	{
		dongle->heap.queue[(dongle->heap.size - 1) / 2] = request;
		dongle->heap.queue[dongle->heap.size] = parent;
	}
	dongle->heap.size++;
}

// check is request needed to swap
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

// remove coder from queue
void	clear_queue_safe(t_dongle *dongle, t_coder *coder)
{
	int	i;

	pthread_mutex_lock(&dongle->mtx_dgl);
	i = dongle->heap.size - 1;
	while (0 <= i)
	{
		if (dongle->heap.queue[i].coder == coder)
		{
			if (dongle->heap.size == 2 && i == 0)
			{
				dongle->heap.queue[i].coder = dongle->heap.queue[1].coder;
				dongle->heap.queue[i].deadline = dongle->heap.queue[1].deadline;
				i++;
			}
			dongle->heap.queue[i].coder = NULL;
			dongle->heap.queue[i].deadline = 0;
			dongle->heap.size --;
			break ;
		}
		i--;
	}
	pthread_mutex_unlock(&dongle->mtx_dgl);
}

// update head coder in queue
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
