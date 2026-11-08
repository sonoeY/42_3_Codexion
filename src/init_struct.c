/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/08 21:15:26 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	init_coders(t_coder **cdrs, t_dongle *dgls, t_table *tbl, int size)
{
	int			i;

	*cdrs = malloc(sizeof(t_coder) * size);
	if (!*cdrs)
		return (false);
	i = 0;
	while (i < size)
	{
		if (size == 1)
			(*cdrs)[i].dgl_left = NULL;
		else
		{
			if (i == 0)
				(*cdrs)[i].dgl_left = &dgls[size - 1];
			else
				(*cdrs)[i].dgl_left = &dgls[i - 1];
		}
		(*cdrs)[i].id = i + 1;
		(*cdrs)[i].dgl_right = &dgls[i];
		(*cdrs)[i].last_compile_start = 0;
		(*cdrs)[i].table = tbl;
		i++;
	}
	return (true);
}

bool	init_dongles(t_dongle **dgls, int size)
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
		(*dgls)[i].heap.size = 0;
		i++;
	}
	return (true);
}

void	init_table(t_table *table, t_args *args, t_coder *cdrs, t_dongle *dgls)
{
	table->args = args;
	table->coders = cdrs;
	table->dongles = dgls;
	table->start_time = get_time_ms();
	table->is_stop = false;
}

// bool	init_mtx_set(t_mutex_set *mtxs, t_table tbl, t_args args)
// {
// 	int	size;
// 	int	i;

// 	size = 2 + (args.number_of_coders);
// 	(*mtxs).items = malloc(sizeof((*mtxs).items) * size);
// 	if (!(*mtxs).items)
// 		return (false);
// 	(*mtxs).items[MTX_TABLE] = &tbl.mtx_tbl;
// 	(*mtxs).items[MTX_LOG] = &tbl.mtx_log;
// 	i = 0;
// 	while (i < size)
// 	{
// 		(*mtxs).items[MTX_LOG + i] = &tbl.dongles[i].mtx_dgl;
// 		i++;
// 	}
// 	(*mtxs).count = 0;
// 	(*mtxs).initialized = 0;
// 	return (true);
// }
