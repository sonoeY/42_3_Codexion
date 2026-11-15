/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_run.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 17:17:30 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/15 20:15:57 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//whether success or failed, free will always occur in main function
bool	thread_routine(t_coder **cdrs, t_args *args, t_table *tbl)
{
	// pthread_t	monitor_thread;
	int			i;

	i = 0;
	// if (pthread_create(&monitor_thread, NULL, monitor_routine, &tbl) != 0)
	// 	return (false);
	if (args->number_of_coders == 1)
		printf("id: %d | this is solo action | is_stop:%d\n", cdrs[i]->id, tbl->is_stop);
	while (args->number_of_coders > 1 && i < args->number_of_coders)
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
	// pthread_join(monitor_thread, NULL);
	return (true);
}
