/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/12 17:22:30 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*routine(void *arg);

//whether success or failed, free will always occur in main function
bool	thread_routine(pthread_t **thread, t_coder **coders, t_args *args)
{
	int		i;

	i = 0;
	while (i < args->number_of_coders)
	{
		if (pthread_create(&(*thread)[i], NULL, routine, &(*coders)[i]) != 0)
			return (false);
		i++;
	}
	return (true);
}

static void	*routine(void *arg)
{
	t_coder	*coder;

	coder = arg;
	printf("coder[%d] said \"I love chicken\"\n", coder->id);
	return (NULL);
}

bool	thread_join(pthread_t **thread, t_args *args)
{
	int	i;

	i = 0;
	while (i < args->number_of_coders)
	{
		if (pthread_join((*thread)[i], NULL) != 0)
			return (false);
		i++;
	}
	return (true);
}
