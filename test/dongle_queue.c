/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_queue.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:04:55 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/19 19:54:49 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// // Each dongle has two adjacent coders, so its heap has at most one child.
// void	queue_request(t_heap *heap, t_request request, bool edf)
// {
// 	t_request	first;

// 	if (heap->size == 1 && edf)
// 	{
// 		first = heap->queue[0];
// 		if (request.deadline < first.deadline
// 			|| (request.deadline == first.deadline
// 				&& request.coder->id < first.coder->id))
// 		{
// 			heap->queue[0] = request;
// 			request = first;
// 		}
// 	}
// 	heap->queue[heap->size] = request;
// 	heap->size++;
// }

// void	remove_request(t_heap *heap, t_coder *coder)
// {
// 	heap->size--;
// 	if (heap->size == 1 && heap->queue[0].coder == coder)
// 		heap->queue[0] = heap->queue[1];
// 	heap->queue[heap->size] = (t_request){0};
// }
