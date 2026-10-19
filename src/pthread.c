/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/20 04:48:10 by soyamagu         ###   ########.fr       */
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
		if (pthread_create(&(*coders)[i].thread, NULL, routine, &(*coders)[i]) != 0)
			return (false);
		i++;
	}
	return (true);
}

static void	*routine(void *arg)
{
	t_coder		*coder;
	long long	init_time;

	coder = arg;
	init_time = coder->system->start_time;
	printf("%lld %d is compiling\n", get_tgap_ms(init_time), coder->id);
	usleep((coder->system->args->time_to_compile) * 1000);
	printf("%lld %d is debugging\n", get_tgap_ms(init_time), coder->id);
	usleep((coder->system->args->time_to_debug) * 1000);
	printf("%lld %d is refactoring\n", get_tgap_ms(init_time), coder->id);
	usleep((coder->system->args->time_to_refactor) * 1000);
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
