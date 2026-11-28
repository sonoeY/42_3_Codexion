/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_routine_solo.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 21:37:53 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/29 01:11:29 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// solo routine
void	*solo_routine(void *arg)
{
	t_coder		*coder;

	coder = (t_coder *)arg;
	if (!wait_for_start(coder->table))
		return (NULL);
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
