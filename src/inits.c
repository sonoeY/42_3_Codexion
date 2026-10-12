/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inits.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/13 04:10:48 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"



bool	init_coders(t_coder **coders, int size)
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
		i++;
	}
	return (true);
}
