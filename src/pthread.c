/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pthread.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/08 15:38:40 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*routine(void *arg);
static bool	get_dgl_safe(t_coder *coder);
static bool	check_flag_stop_safe(t_table *table);
static bool	is_dgl_available(t_dongle *dgl_left, t_dongle *dgl_right, t_coder *coder);
bool		thread_join(t_coder *coders, t_args *args);
// static bool	run_safe(pthread_mutex_t *mtx, bool (*f)(long long, int), long long time, int id, int dur);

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

static void	*routine(void *cdr)
{
	t_coder			*coder;
	long long		time_st;
	long long		dur;
	pthread_mutex_t	*mtx_table;

	coder = cdr;
	time_st = coder->table->start_time;
	mtx_table = &coder->table->mtx_table;

	while (!check_flag_stop_safe(coder->table))
	{
		if (check_flag_stop_safe(coder->table))
			return (NULL);

		//solo
		if (coder->table->args->number_of_coders == 1)
		{
			printf("solo");
			return (NULL);
		}

		// 左右dongleのheapへ要求登録（FIFO / EDF）

		// get dgl
		if (!get_dgl_safe(coder))
		{
			//clear dgl request queue
			return (NULL);
		}
		//compil
		dur = coder->table->args->time_to_compile;
		if (!run_safe(mtx_table, *run_compile, time_st, coder->id, dur))
			return (NULL);

		//dongle release
		pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
		pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
		coder->dgl_left->is_used = false;
		coder->dgl_right->is_used = false;
		coder->dgl_left->ready_at = get_diff_ms(time_st) + coder->table->args->dongle_cooldown;
		coder->dgl_right->ready_at = get_diff_ms(time_st) + coder->table->args->dongle_cooldown;
		pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
		coder->compile_count++;
		if (coder->compile_count == coder->table->args->number_of_compiles_required)
		{
			pthread_mutex_lock(&coder->table->mtx_table);
			coder->table->is_stop = true;
			pthread_mutex_unlock(&coder->table->mtx_table);
			return (NULL);
		}

		//debug
		dur = coder->table->args->time_to_debug;
		if (!run_safe(mtx_table, *run_debug, time_st, coder->id, dur))
			return (NULL);
		//refactoring
		dur = coder->table->args->time_to_refactor;
		if (!run_safe(mtx_table, *run_refactor, time_st, coder->id, dur))
			return (NULL);
	}
	return (NULL);
}


static bool	get_dgl_safe(t_coder *coder)
{
	// dglとれるまで
	while (!check_flag_stop_safe(coder->table))
	{
		if (check_flag_stop_safe(coder->table))
			return (false);
		pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
		pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
		if (is_dgl_available(coder->dgl_left, coder->dgl_right, coder))
			break ;
		pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
		pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		// 一旦これで眠る
		usleep(1000);
	}
	coder->dgl_left->is_used = true;
	printf("%lld %d has taken a dongle\n", get_diff_ms(coder->table->start_time), coder->id);
	coder->dgl_right->is_used = true;
	printf("%lld %d has taken a dongle\n", get_diff_ms(coder->table->start_time), coder->id);
	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return (true);
}

static bool	check_flag_stop_safe(t_table *table)
{
	pthread_mutex_lock(&table->mtx_table);
	if (table->is_stop == true)
	{
		pthread_mutex_unlock(&table->mtx_table);
		return (true);
	}
	pthread_mutex_unlock(&table->mtx_table);
	return (false);
}

static bool	is_dgl_available(t_dongle *dgl_left, t_dongle *dgl_right, t_coder *coder)
{
	// 左右のdongleが使用中でないか
	if (dgl_left->is_used || dgl_right->is_used)
		return (false);
	// cooldownが終了しているか
	if (!(get_time_ms() >= dgl_left->ready_at && get_time_ms() >= dgl_right->ready_at))
		return (false);
	// 自分がFIFO/EDFの優先順位で取得可能か
	if (dgl_left->heap.coders[0].coder->id != coder->id
		|| dgl_right->heap.coders[0].coder->id != coder->id)
		return (false);
	return (true);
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

// static bool	run_safe(pthread_mutex_t *mtx, bool (*f)(long long, int), long long time_st, int id, int dur)
// {
// 	bool	res;

// 	pthread_mutex_lock(mtx);
// 	res = (*f)(time_st, id);
// 	pthread_mutex_unlock(mtx);
// 	if (!res)
// 		return (false);
// 	if (usleep(dur * 1000) < 0)
// 		return (false);
// 	return (true);
// }

// bool	print_log(どの段階か, )
