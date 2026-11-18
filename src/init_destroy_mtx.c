/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_destroy_mtx.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 19:26:23 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/18 23:35:47 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_mtxs(t_table *tbl, t_dongle *dgls, int size)
{
	int	i;

	i = 0;
	if (pthread_mutex_init(&tbl->mtx_stop, NULL) != 0)
		return (i);
	i++;
	if (pthread_mutex_init(&tbl->mtx_log, NULL) != 0)
		return (i);
	i++;
	if (pthread_mutex_init(&tbl->mtx_count, NULL) != 0)
		return (i);
	i++;
	while (i - TABLE_MTX_NUM < size)
	{
		if (pthread_mutex_init(&dgls[i - TABLE_MTX_NUM].mtx_dgl, NULL) != 0)
			return (i);
		i++;
	}
	return (i);
}

void	destroy_mtxs(t_table *tbl, t_dongle *dgls, int initialized)
{
	if (initialized == 0)
		return ;
	while (initialized > TABLE_MTX_NUM)
	{
		initialized--;
		pthread_mutex_destroy(&dgls[initialized - TABLE_MTX_NUM].mtx_dgl);
	}
	if (initialized == 3)
	{
		pthread_mutex_destroy(&tbl->mtx_count);
		initialized--;
	}
	if (initialized == 2)
	{
		pthread_mutex_destroy(&tbl->mtx_log);
		initialized--;
	}
	if (initialized == 1)
		pthread_mutex_destroy(&tbl->mtx_stop);
	return ;
}
