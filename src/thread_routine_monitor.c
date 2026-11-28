/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routine_monitor.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 00:37:36 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/29 01:11:38 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	check_burnout_safe(t_table *table, int *burned_id);
static int	print_burnout_safe(t_table *tbl, int id);
static bool	check_counts_safe(t_table *table);

// monitor routine
void	*monitor_routine(void *arg)
{
	t_table	*table;
	int		burned_id;

	table = (t_table *)arg;
	burned_id = 0;
	if (!wait_for_start(table))
		return (NULL);
	while (!check_flag_stop_safe(table))
	{
		pthread_mutex_lock(&table->mtx_stop);
		if (check_burnout_safe(table, &burned_id) || check_counts_safe(table))
		{
			if (burned_id > 0)
				print_burnout_safe(table, burned_id);
			table->is_stop = true;
			pthread_mutex_unlock(&table->mtx_stop);
			return (NULL);
		}
		pthread_mutex_unlock(&table->mtx_stop);
		usleep(500);
	}
	return (NULL);
}

static bool	check_burnout_safe(t_table *table, int *burned_id)
{
	t_coder		*cdr;
	long long	start_ms;
	long long	deadline;
	int			i;

	cdr = table->coders;
	start_ms = table->start_ms;
	deadline = table->args->time_to_burnout;
	i = 0;
	while (i < table->args->number_of_coders)
	{
		if (get_diff_ms(start_ms) - (cdr[i].last_compile_start) >= deadline)
		{
			*burned_id = cdr[i].id;
			return (true);
		}
		i++;
	}
	return (false);
}

static int	print_burnout_safe(t_table *tbl, int id)
{
	pthread_mutex_lock(&tbl->mtx_log);
	if (printf("%lld %d burned out\n", get_diff_ms(tbl->start_ms), id) < 0)
	{
		pthread_mutex_unlock(&tbl->mtx_log);
		return (ERROR);
	}
	pthread_mutex_unlock(&tbl->mtx_log);
	return (SUCCESS);
}

static bool	check_counts_safe(t_table *table)
{
	int	required;
	int	i;

	required = table->args->number_of_compiles_required;
	i = 0;
	while (i < table->args->number_of_coders)
	{
		if (table->coders[i].compile_count < required)
		{
			return (false);
		}
		i++;
	}
	return (true);
}
