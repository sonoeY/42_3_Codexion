/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_run.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/27 22:24:02 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	check_counts_safe(t_table *table);
static bool	check_burnout_safe(t_table *table);

// core function
bool	thread_routine(t_coder **cdrs, t_args *args, t_table *tbl)
{
	void		*(*routine)(void *);
	pthread_t	monitor_thread;
	bool		error;
	int			i;

	error = 0;
	i = 0;
	if (pthread_create(&monitor_thread, NULL, monitor_routine, tbl) != 0)
		return (false);
	if (args->number_of_coders == 1)
		routine = solo_routine;
	else
		routine = coder_routine;
	while (i < args->number_of_coders)
	{
		if (pthread_create(&(*cdrs)[i].thread, NULL, routine, &(*cdrs)[i]) != 0)
		{
			error = true;
			break ;
		}
		i++;
	}
	while (i - 1 >= 0)
	{
		pthread_join((*cdrs)[i - 1].thread, NULL);
		i--;
	}
	pthread_join(monitor_thread, NULL);
	if (error)
		return (false);
	return (true);
}

// monitor routine
void	*monitor_routine(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	while (!check_flag_stop_safe(table))
	{
		if (check_burnout_safe(table) || check_counts_safe(table))
			break ;
		usleep(1000);
	}
	pthread_mutex_lock(&table->mtx_stop);
	table->is_stop = true;
	pthread_mutex_unlock(&table->mtx_stop);
	return (NULL);
}

static bool	check_counts_safe(t_table *table)
{
	int		required;
	int		i;

	required = table->args->number_of_compiles_required;
	i = 0;
	pthread_mutex_lock(&table->mtx_count);
	while (i < table->args->number_of_coders)
	{
		if (table->coders[i].compile_count < required)
		{
			pthread_mutex_unlock(&table->mtx_count);
			return (false);
		}
		i++;
	}
	pthread_mutex_unlock(&table->mtx_count);
	return (true);
}

static bool	check_burnout_safe(t_table *table)
{
	t_coder		*cdr;
	long long	start_ms;
	long long	deadline;
	int			i;

	cdr = table->coders;
	start_ms = table->start_ms;
	deadline = table->args->time_to_burnout;
	i = 0;
	pthread_mutex_lock(&table->mtx_count);
	while (i < table->args->number_of_coders)
	{
		if (get_diff_ms(start_ms) - (cdr[i].last_compile_start) >= deadline)
		{
			pthread_mutex_unlock(&table->mtx_count);
			if (print_log_safe(BURNOUT, table, table->coders[i].id) != SUCCESS)
				return (false);
			return (true);
		}
		i++;
	}
	pthread_mutex_unlock(&table->mtx_count);
	return (false);
}

// solo routine
void	*solo_routine(void *arg)
{
	t_coder		*coder;

	coder = (t_coder *)arg;
	if (check_flag_stop_safe(coder->table))
		return (NULL);
	pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	coder->dgl_right->is_used = true;
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	if (print_log_safe(GET_DONGLE, coder->table, coder->id) == SUCCESS)
	{
		while (!check_flag_stop_safe(coder->table))
			usleep(1000);
	}
	pthread_mutex_lock(&coder->dgl_right->mtx_dgl);
	coder->dgl_right->is_used = false;
	pthread_mutex_unlock(&coder->dgl_right->mtx_dgl);
	return (NULL);
}
