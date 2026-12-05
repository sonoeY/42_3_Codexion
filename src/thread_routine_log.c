/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routine_log.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 17:32:56 by soyamagu          #+#    #+#             */
/*   Updated: 2026/12/05 19:36:02 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	interval_per_1000ms(t_table *tbl, long long duration);

bool	run_compile(t_coder *coder, char *act, t_table *tbl, int id)
{
	long long	curr;
	long long	deadline;

	pthread_mutex_lock(&coder->table->mtx_stop);
	curr = get_diff_ms(tbl->start_ms);
	deadline = tbl->args->time_to_burnout;
	if (tbl->is_stop || curr - coder->last_compile_start >= deadline)
	{
		pthread_mutex_unlock(&coder->table->mtx_stop);
		return (false);
	}
	coder->last_compile_start = curr;
	pthread_mutex_unlock(&coder->table->mtx_stop);
	if (print_log_safe(act, tbl, id) != SUCCESS)
		return (false);
	if (!interval_per_1000ms(tbl, tbl->args->time_to_compile))
		return (false);
	pthread_mutex_lock(&coder->table->mtx_stop);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->table->mtx_stop);
	return (true);
}

bool	run_debug(char *act, t_table *tbl, int id)
{
	if (print_log_safe(act, tbl, id) != SUCCESS)
		return (false);
	if (!interval_per_1000ms(tbl, tbl->args->time_to_debug))
		return (false);
	return (true);
}

bool	run_refactor(char *act, t_table *tbl, int id)
{
	if (print_log_safe(act, tbl, id) != SUCCESS)
		return (false);
	if (!interval_per_1000ms(tbl, tbl->args->time_to_refactor))
		return (false);
	return (true);
}

// help coder sleep & wake frequently while routine actions
static bool	interval_per_1000ms(t_table *tbl, long long duration)
{
	long long	start;

	start = get_diff_ms(tbl->start_ms);
	while (!check_flag_stop_safe(tbl))
	{
		if (get_diff_ms(tbl->start_ms) - start >= duration)
			return (true);
		usleep(1000);
	}
	return (false);
}

// print function with pthread_mtx_lock & unlock
int	print_log_safe(char *act, t_table *tbl, int id)
{
	long long	start_ms;
	int			ret;

	start_ms = tbl->start_ms;
	ret = 0;
	pthread_mutex_lock(&tbl->mtx_stop);
	if (tbl->is_stop)
	{
		pthread_mutex_unlock(&tbl->mtx_stop);
		return (ERROR);
	}
	pthread_mutex_lock(&tbl->mtx_log);
	if (strcmp(act, GET_DONGLE) == 0)
		ret = printf("%lld %d has taken a dongle\n", get_diff_ms(start_ms), id);
	else if (strcmp(act, COMPILE) == 0)
		ret = printf("%lld %d is compiling\n", get_diff_ms(start_ms), id);
	else if (strcmp(act, DEBUG) == 0)
		ret = printf("%lld %d is debugging\n", get_diff_ms(start_ms), id);
	else if (strcmp(act, REFACTOR) == 0)
		ret = printf("%lld %d is refactoring\n", get_diff_ms(start_ms), id);
	pthread_mutex_unlock(&tbl->mtx_log);
	pthread_mutex_unlock(&tbl->mtx_stop);
	if (ret <= 0)
		return (ERROR);
	return (SUCCESS);
}
