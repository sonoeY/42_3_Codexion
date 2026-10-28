/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/28 17:03:29 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*routine(void *arg);
static bool	run_safe(pthread_mutex_t *mtx, bool (*f)(long long, int), long long time, int id, int dur);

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
	t_coder			*coder;
	long long		time_st;
	long long		dur;
	pthread_mutex_t	*mtx_sim;

	coder = arg;
	time_st = coder->sim->start_time;
	mtx_sim = &coder->sim->mtx_sim;

	//check and get dongle -> id odd / even アクセスする順番変える。
	while(1)
	{
		//終了フラグ is true -> thread_join エラーステータスを入れる？
		if (coder->sim->stop)
			return (NULL);
		if (coder->id % 2 == 0)
		{
			pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
			pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
			if (!(coder->dgl_left->is_used) && !(coder->dgl_right->is_used))
			{
				coder->dgl_right->is_used = true;
				coder->dgl_left->is_used = true;
				pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
				pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
				break ;
			}
			pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
			pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
		}
		else
		{
			pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
			pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
			if (!(coder->dgl_left->is_used) && !(coder->dgl_right->is_used))
			{
				coder->dgl_left->is_used = true;
				coder->dgl_right->is_used = true;
				pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
				pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
				break ;
			}
			pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
			pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		}
	}

	//compil
	dur = coder->sim->args->time_to_compile;
	if (!run_safe(mtx_sim, *run_compile, time_st, coder->id, dur))
		return (NULL);

	//dongle release
	pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
	coder->dgl_left->is_used = false;
	coder->dgl_right->is_used = false;
	coder->dgl_left->ready_at = get_diff_ms(time_st) + coder->sim->args->dongle_cooldown;
	coder->dgl_right->ready_at = get_diff_ms(time_st) + coder->sim->args->dongle_cooldown;
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
	coder->compile_count++;
	if (coder->compile_count == coder->sim->args->number_of_compiles_required)
	{
		pthread_mutex_lock(&coder->sim->mtx_sim);
		coder->sim->stop = true;
		pthread_mutex_unlock(&coder->sim->mtx_sim);
		return (NULL);
	}

	//debug
	dur = coder->sim->args->time_to_debug;
	if (!run_safe(mtx_sim, *run_debug, time_st, coder->id, dur))
		return (NULL);
	//refactoring
	dur = coder->sim->args->time_to_refactor;
	if (!run_safe(mtx_sim, *run_refactor, time_st, coder->id, dur))
		return (NULL);
	return (NULL);
}

bool	thread_join(t_coder *coders, t_args *args)
{
	int	i;

	i = 0;
	while (i < args->number_of_coders)
	{
		if (pthread_join(coders[i].thread, NULL) != 0)
			return (false);
		i++;
	}
	return (true);
}

static bool	run_safe(pthread_mutex_t *mtx, bool (*f)(long long, int), long long time_st, int id, int dur)
{
	bool	res;

	pthread_mutex_lock(mtx);
	res = (*f)(time_st, id);
	pthread_mutex_unlock(mtx);
	if (!res)
		return (false);
	if (usleep(dur * 1000) < 0)
		return (false);
	return (true);
}
