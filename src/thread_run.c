/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_run.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/15 12:52:05 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	*monitor_routine(void *arg);
static void	*coder_routine(void *arg);
// static bool	get_dgl_safe(t_coder *coder);
// static bool	check_flag_stop_safe(t_table *table);
// static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder);
// bool		thread_join(t_coder *cdrs, t_args *args, int size);

//whether success or failed, free will always occur in main function
bool	thread_routine(t_coder **cdrs, t_args *args, t_table *tbl)
{
	pthread_t	monitor_thread;
	int			i;

	i = 0;
	if (pthread_create(&monitor_thread, NULL, monitor_routine, &tbl) != 0)
		return (false);
	if (args->number_of_coders == 1)
	{
		printf("this is solo action\n");
		return (true);
	}
	while (i < args->number_of_coders)
	{
		if (pthread_create(&(*cdrs)[i].thread, NULL, coder_routine, &(*cdrs)[i]) != 0)
			break ;
		i++;
	}
	while (i - 1 >= 0)
	{
		pthread_join((*cdrs)[i - 1].thread, NULL);
		i--;
	}
	pthread_join(monitor_thread, NULL);
	return (true);
}

static void	*monitor_routine(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	while (is_stop flagがfalseの間)
	{
		// coder 毎の last_compile_startを取得しdeadline確認
		// if (deadline 超えてるcoder いる)
			// burn out log　出力　(log mutex lock&unlockで安全に出力
			break ;
		if (全coder compile 回数満たしてる)
			break ;
		usleep(1000);
	}
	pthread_mutex_lock(&table->mtx_tbl);
	table->is_stop = true;
	pthread_mutex_unlock(&table->mtx_tbl);
	return (NULL);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	// long long	time_st;

	coder = (t_coder *)arg;
	// time_st = coder->table->start_time;

	// while (!check_flag_stop_safe(coder->table))
	// {
		// if (check_flag_stop_safe(coder->table))
		// 	return (NULL);

		// 左右dongleのheapへ要求登録（FIFO / EDF）
		// if (!get_dgl_safe(coder))
		// {
		// 	//clear dgl request queue
		// 	return (NULL);
		// }
		// if (!run_compile(coder, COMPILE, coder->table, coder->id))
		// 	return (NULL);
		// pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
		// pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
		// coder->dgl_left->is_used = false;
		// coder->dgl_right->is_used = false;
		// coder->dgl_left->ready_at = get_diff_ms(time_st) + coder->table->args->dongle_cooldown;
		// coder->dgl_right->ready_at = get_diff_ms(time_st) + coder->table->args->dongle_cooldown;
		// pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
		// pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);

	// 	if (coder->compile_count == coder->table->args->number_of_compiles_required)
	// 	{
	// 		pthread_mutex_lock(&coder->table->mtx_tbl);
	// 		coder->table->is_stop = true;
	// 		pthread_mutex_unlock(&coder->table->mtx_tbl);
	// 		return (NULL);
	// 	}

	// 	if (!run_debug(DEBUG, coder->table, coder->id))
	// 		return (NULL);
	// 	if (!run_refactor(REFACTOR, coder->table, coder->id))
	// 		return (NULL);
	// }
	pthread_mutex_lock(&(coder)->table->mtx_log);
	printf("OK\n");
	pthread_mutex_unlock(&(coder)->table->mtx_log);
	return (NULL);
}

// static bool	get_dgl_safe(t_coder *coder)
// {
// 	// dglとれるまで
// 	while (!check_flag_stop_safe(coder->table))
// 	{
// 		if (check_flag_stop_safe(coder->table))
// 			return (false);
// 		pthread_mutex_lock(&coder->dgl_left->mtx_dgl);
// 		pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
// 		if (is_dgl_available(coder->dgl_left, coder->dgl_right, coder))
// 			break ;
// 		pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
// 		pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
// 		// 一旦これで眠る
// 		usleep(1000);
// 	}
// 	coder->dgl_left->is_used = true;
// 	if (print_log_safe(GET_DONGLE, coder->table, coder->id) != 0)
// 		return (NULL);
// 	coder->dgl_right->is_used = true;
// 	if (print_log_safe(GET_DONGLE, coder->table, coder->id) != 0)
// 		return (NULL);
// 	pthread_mutex_unlock(&coder->dgl_left->mtx_dgl);
// 	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
// 	return (true);
// }

// static bool	check_flag_stop_safe(t_table *table)
// {
// 	pthread_mutex_lock(&table->mtx_tbl);
// 	if (table->is_stop == true)
// 	{
// 		pthread_mutex_unlock(&table->mtx_tbl);
// 		return (true);
// 	}
// 	pthread_mutex_unlock(&table->mtx_tbl);
// 	return (false);
// }

// static bool	is_dgl_available(t_dongle *dgl_l, t_dongle *dgl_r, t_coder *coder)
// {
// 	if (dgl_l->is_used || dgl_r->is_used)
// 		return (false);
// 	if (!(get_time_ms() >= dgl_l->ready_at && get_time_ms() >= dgl_r->ready_at))
// 		return (false);
// 	// 自分がFIFO/EDFの優先順位で取得可能か
// 	if (dgl_l->heap.cdrs[0].coder->id != coder->id
// 		|| dgl_r->heap.cdrs[0].coder->id != coder->id)
// 		return (false);
// 	return (true);
// }

// bool	thread_join(t_coder *cdrs, t_args *args, int size)
// {
// 	while (size >= 0)
// 	{
// 		if (pthread_join(cdrs[i].thread, NULL) != 0)
// 			return (false);
// 		size--;
// 	}
// 	return (true);
// }
