/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routine.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/12/05 19:55:16 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static	void	update_run_status(int i, bool *thd_status, t_table *tbl);

// core function
bool	thread_routine(t_coder **cdrs, t_args *args, t_table *tbl)
{
	pthread_t	monitor_thread;
	bool		run_status;
	int			i;
	void		*(*routine)(void *);

	if (pthread_create(&monitor_thread, NULL, monitor_routine, tbl) != 0)
		return (false);
	routine = coder_routine;
	if (args->number_of_coders == 1)
		routine = solo_routine;
	i = 0;
	while (i < args->number_of_coders)
	{
		if (pthread_create(&(*cdrs)[i].thread, NULL, routine, &(*cdrs)[i]) != 0)
			break ;
		i++;
	}
	update_run_status(i, &run_status, tbl);
	while (i - 1 >= 0)
	{
		pthread_join((*cdrs)[i - 1].thread, NULL);
		i--;
	}
	pthread_join(monitor_thread, NULL);
	return (run_status);
}

static	void	update_run_status(int i, bool *thd_status, t_table *tbl)
{
	if (i < tbl->args->number_of_coders)
		*thd_status = false;
	else
		*thd_status = true;
	pthread_mutex_lock(&tbl->mtx_stop);
	if (*thd_status)
	{
		tbl->start_ms = get_curr_ms();
		tbl->state = START;
	}
	else
		tbl->state = ABORT;
	pthread_mutex_unlock(&tbl->mtx_stop);
}
