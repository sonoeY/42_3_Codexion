/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/25 18:17:56 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*routine(void *arg);
static bool	routine_safe(pthread_mutex_t *mtx, bool (*f)(long long, int), long long time_diff, int id, int duration);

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
	init_time = coder->simulator->start_time;
	pthread_mutex_lock(&coder->simulator->print_mutex);
	printf("%lld %d attempt to access dongle %d & %d\n", get_tgap_ms(init_time), coder->id, coder->dongle_left->id, coder->dongle_right->id);
	pthread_mutex_unlock(&coder->simulator->print_mutex);
	if (!routine_safe(&coder->simulator->print_mutex, *run_compile, get_tgap_ms(init_time), coder->id, coder->simulator->args->time_to_compile))
		return (NULL);
	// pthread_mutex_lock(&coder->simulator->print_mutex);
	// printf("%lld %d is compiling\n", get_tgap_ms(init_time), coder->id);
	// pthread_mutex_unlock(&coder->simulator->print_mutex);
	// usleep((coder->simulator->args->time_to_compile) * 1000);
	pthread_mutex_lock(&coder->simulator->print_mutex);
	printf("%lld %d is debugging\n", get_tgap_ms(init_time), coder->id);
	pthread_mutex_unlock(&coder->simulator->print_mutex);
	usleep((coder->simulator->args->time_to_debug) * 1000);
	pthread_mutex_lock(&coder->simulator->print_mutex);
	printf("%lld %d is refactoring\n", get_tgap_ms(init_time), coder->id);
	pthread_mutex_unlock(&coder->simulator->print_mutex);
	usleep((coder->simulator->args->time_to_refactor) * 1000);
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

static bool	routine_safe(pthread_mutex_t *mtx, bool (*f)(long long, int), long long time_diff, int id, int duration)
{
	bool	res;

	pthread_mutex_lock(mtx);
	res = (*f)(time_diff, id);
	pthread_mutex_unlock(mtx);
	if (!res)
		return (false);
	usleep(duration * 1000);
	return (true);
}
