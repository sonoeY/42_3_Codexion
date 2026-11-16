/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_log.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 17:32:56 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/16 20:32:35 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	run_compile(t_coder *coder, char *act, t_table *tbl, int id)
{
	if (check_flag_stop_safe(tbl))
		return (false);
	pthread_mutex_lock(&coder->table->mtx_count);
	coder->last_compile_start = get_diff_ms(tbl->start_time);
	pthread_mutex_unlock(&coder->table->mtx_count);
	if (print_log_safe(act, tbl, id) != 0)
		return (false);
	usleep(tbl->args->time_to_compile * 1000);
	pthread_mutex_lock(&coder->table->mtx_count);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->table->mtx_count);
	return (true);
}

bool	run_debug(char *act, t_table *tbl, int id)
{
	if (check_flag_stop_safe(tbl))
		return (false);
	if (print_log_safe(act, tbl, id) != 0)
		return (false);
	usleep(tbl->args->time_to_debug * 1000);
	return (true);
}

bool	run_refactor(char *act, t_table *tbl, int id)
{
	if (check_flag_stop_safe(tbl))
		return (false);
	if (print_log_safe(act, tbl, id) != 0)
		return (false);
	usleep(tbl->args->time_to_refactor * 1000);
	return (true);
}

int	print_log_safe(char *act, t_table *tbl, int id)
{
	long long	time_st;
	int			res;

	time_st = tbl->start_time;
	res = 0;
	pthread_mutex_lock(&tbl->mtx_log);
	if (strcmp(act, GET_DONGLE) == 0)
		res = printf("%lld %d has taken a dongle\n", get_diff_ms(time_st), id);
	else if (strcmp(act, COMPILE) == 0)
		res = printf("%lld %d is compiling\n", get_diff_ms(time_st), id);
	else if (strcmp(act, DEBUG) == 0)
		res = printf("%lld %d is debugging\n", get_diff_ms(time_st), id);
	else if (strcmp(act, REFACTOR) == 0)
		res = printf("%lld %d is refactoring\n", get_diff_ms(time_st), id);
	else if (strcmp(act, BURNOUT) == 0)
		res = printf("%lld %d burned out\n", get_diff_ms(time_st), id);
	else
		res = ERROR;
	pthread_mutex_unlock(&tbl->mtx_log);
	// printf("%s: %d\n", act, res);
	if (res < 0)
		return (ERROR);
	return (SUCCESS);
}
