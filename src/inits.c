/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inits.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/12 11:21:33 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//memory allocate for the number of threads
bool	alloc_thd_ids(pthread_t **threads, int size)
{
	*threads = malloc(sizeof(pthread_t) * size);
	if (!*threads)
		return (false);
	return (true);
}

bool	init_coders(t_coder **coders, int size)
{
	int		i;

	*coders = malloc(sizeof(t_coder) * size);
	if (!*coders)
		return (false);
	i = 0;
	while (i < size)
	{
		(*coders)[i].id = i + 1;
		i++;
	}
	return (true);
}