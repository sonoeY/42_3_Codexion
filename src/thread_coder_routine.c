/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_coder_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 21:04:55 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/12 21:09:51 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	// long long	time_st;

	coder = (t_coder *)arg;
	// time_st = coder->table->start_time;

	while (!check_flag_stop_safe(coder->table))
	{
		// if (check_flag_stop_safe(coder->table))
		// 	return (NULL);

		// 左右dongleのheapへ要求登録（FIFO / EDF）
		// if (!get_dgl_safe(coder))
		// {
		// 	//clear dgl request queue
		// 	return (NULL);
		// }
		if (!run_compile(coder, COMPILE, coder->table, coder->id))
			return (NULL);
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
	}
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