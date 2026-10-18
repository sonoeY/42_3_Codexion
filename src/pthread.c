/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/18 19:03:31 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*routine(void *arg);

//whether success or failed, free will always occur in main function
bool	thread_routine(t_coder **coders, t_args *args)
{
	int		i;

	i = 0;
	while (i < args->number_of_coders)
	{
		// if (pthread_create(&(*thread)[i], NULL, routine, &(*coders)[i]) != 0)
		if (pthread_create(&(*coders)[i].thread, NULL, routine, &(*coders)[i]) != 0)
			return (false);
		i++;
	}
	return (true);
}

static void	*routine(void *arg)
{
	t_coder	*coder;

	coder = arg;
	printf("%d is compiling\n", coder->id);
	printf("%d is debugging\n", coder->id);
	printf("%d is refactoring\n", coder->id);
	return (NULL);
}

bool	thread_join(t_coder *coders, t_args *args)
{
	int	i;

	i = 0;
	while (i < args->number_of_coders)
	{
		// coders[i]
		// *(coders + i)
		if (pthread_join(coders[i].thread, NULL) != 0)
			return (false);
		i++;
	}
	return (true);
}
