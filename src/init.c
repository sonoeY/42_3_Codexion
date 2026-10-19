/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/20 04:31:49 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	init_coders(t_coder **coders, t_system *system, int size)
{
	int			i;

	*coders = malloc(sizeof(t_coder) * size);
	if (!*coders)
		return (false);
	i = 0;
	while (i < size)
	{
		(*coders)[i].id = i + 1;
		// (*coders)[i].dongle_left =
		// (*coders)[i].dongle_right
		(*coders)[i].last_compile_start = 0;
		(*coders)[i].system = system;
		i++;
	}
	return (true);
}

void	init_system(t_system *system, t_args *args)
{
	system->args = args;
	system->coders = NULL;
	// system->dongles = NULL;
	system->start_time = get_time_ms();
	system->stop = false;
}
