/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_destroy_mtx.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 19:26:23 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/08 21:46:11 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_mtxs(t_table *tbl, t_dongle *dgls, int size)
{
	int	i;

	i = 0;
	if (pthread_mutex_init(&tbl->mtx_tbl, NULL) != 0)
		return (i);
	i++;
	if (pthread_mutex_init(&tbl->mtx_log, NULL) != 0)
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
	if (initialized > TABLE_MTX_NUM)
	{
		pthread_mutex_destroy(&dgls[initialized].mtx_dgl);
		initialized--;
	}
	if (initialized == TABLE_MTX_NUM)
	{
		pthread_mutex_destroy(&tbl->mtx_tbl);
		initialized--;
	}
	else
		pthread_mutex_destroy(&tbl->mtx_log);
	return ;
}
