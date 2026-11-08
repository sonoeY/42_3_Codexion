/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/08 09:51:35 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	init_coders(t_coder **coders, t_dongle *dongles, t_simulator *sim, int size)
{
	int			i;

	*coders = malloc(sizeof(t_coder) * size);
	if (!*coders)
		return (false);
	i = 0;
		//size == 1 は left_dongle == right_dongle のため、注意が必要
	while (i < size)
	{
		(*coders)[i].id = i + 1;
		if (size == 1)
			(*coders)[i].dgl_left = NULL;
		else
		{
			if (i == 0)
				(*coders)[i].dgl_left = &dongles[size - 1];
			else
				(*coders)[i].dgl_left = &dongles[i - 1];
		}
		(*coders)[i].dgl_right = &dongles[i];
		(*coders)[i].last_compile_start = 0;
		(*coders)[i].sim = sim;
		i++;
	}
	return (true);
}

bool	init_dongles(t_dongle **dongles, int size)
{
	int	i;

	*dongles = malloc(sizeof(t_dongle) * size);
	if (!*dongles)
		return (false);
	i = 0;
	while (i < size)
	{
		(*dongles)[i].id = i + 1;
		(*dongles)[i].is_used = false;
		(*dongles)[i].ready_at = 0;
		// (*dongles)[i].heap = ;
		i++;
	}
	return (true);
}

void	init_simulator(t_simulator *sim, t_args *args, t_coder *coders, t_dongle *dongles)
{
	sim->args = args;
	sim->coders = coders;
	sim->dongles = dongles;
	sim->start_time = get_time_ms();
	sim->is_stop = false;
}
