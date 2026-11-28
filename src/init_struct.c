/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/29 00:43:14 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	init_coders(t_coder **cdrs, t_dongle *dgls, t_table *tbl, int size);
static bool	init_dongles(t_dongle **dgls, int size);
static void	init_heap(t_dongle *dgl);
static bool	init_tbl(t_table *tbl, t_args *args, t_coder *cdrs, t_dongle *dgls);

bool	set_table(t_table *tbl, t_args *args, t_coder **cdrs, t_dongle **dgls)
{
	if (!init_dongles(dgls, args->number_of_coders))
		return (false);
	if (!init_coders(cdrs, *dgls, tbl, args->number_of_coders))
		return (false);
	init_tbl(tbl, args, *cdrs, *dgls);
	return (true);
}

static bool	init_dongles(t_dongle **dgls, int size)
{
	int	i;

	*dgls = malloc(sizeof(t_dongle) * size);
	if (!*dgls)
		return (false);
	i = 0;
	while (i < size)
	{
		(*dgls)[i].id = i + 1;
		(*dgls)[i].is_used = false;
		(*dgls)[i].ready_at = 0;
		init_heap(&(*dgls)[i]);
		i++;
	}
	return (true);
}

static void	init_heap(t_dongle *dgl)
{
	dgl->heap.queue[0].coder = NULL;
	dgl->heap.queue[1].coder = NULL;
	dgl->heap.queue[0].deadline = 0;
	dgl->heap.queue[1].deadline = 0;
	dgl->heap.size = 0;
	return ;
}

static bool	init_coders(t_coder **cdrs, t_dongle *dgls, t_table *tbl, int size)
{
	int			i;

	*cdrs = malloc(sizeof(t_coder) * size);
	if (!*cdrs)
		return (false);
	i = 0;
	while (i < size)
	{
		(*cdrs)[i].id = i + 1;
		if (size == 1)
			(*cdrs)[i].dgl_left = NULL;
		else
		{
			if (i == 0)
				(*cdrs)[i].dgl_left = &dgls[size - 1];
			else
				(*cdrs)[i].dgl_left = &dgls[i - 1];
		}
		(*cdrs)[i].dgl_right = &dgls[i];
		(*cdrs)[i].last_compile_start = 0;
		(*cdrs)[i].compile_count = 0;
		(*cdrs)[i].table = tbl;
		i++;
	}
	return (true);
}

static bool	init_tbl(t_table *tbl, t_args *args, t_coder *cdrs, t_dongle *dgls)
{
	if (!tbl || !args || !cdrs || !dgls)
		return (false);
	tbl->state = WAITING;
	tbl->args = args;
	tbl->coders = cdrs;
	tbl->dongles = dgls;
	tbl->start_ms = get_curr_ms();
	tbl->is_stop = false;
	return (true);
}
