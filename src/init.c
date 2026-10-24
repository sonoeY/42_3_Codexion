/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/24 22:03:16 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	init_coders(t_coder **coders, t_dongle *dongles, t_simulator *simulator, int size)
{
	int			i;
	int			tmp;

	*coders = malloc(sizeof(t_coder) * size);
	if (!*coders)
		return (false);
	i = 0;
	while (i < size)
	{
		(*coders)[i].id = i + 1;
		(*coders)[i].dongle_left = &dongles[i];
		tmp = i + 1;
		if (tmp >= size)
			tmp = tmp - size;
		(*coders)[i].dongle_right = &dongles[tmp];
		(*coders)[i].last_compile_start = 0;
		(*coders)[i].simulator = simulator;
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
		// (*dongles)[i].available_at = ;
		// (*dongles)[i].heap = ;
		// (*dongles)[i].mutex = ;
		i++;
	}
	return (true);
}

void	init_simulator(t_simulator *simulator, t_args *args, t_coder *coders, t_dongle *dongles)
{
	simulator->args = args;
	simulator->coders = coders;
	simulator->dongles = dongles;
	simulator->start_time = get_time_ms();
	simulator->stop = false;
}
