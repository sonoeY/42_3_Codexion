/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 21:38:01 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/29 03:03:11 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	get_curr_ms(void)
{
	struct timeval	time;
	long long		curr;

	gettimeofday(&time, NULL);
	curr = (time.tv_sec * 1000LL) + (time.tv_usec / 1000LL);
	return (curr);
}

long long	get_diff_ms(long long init_time)
{
	long long		curr;

	curr = get_curr_ms();
	if (curr < 0)
		return (ERROR);
	return (curr - init_time);
}

bool	wait_for_start(t_table *tbl)
{
	while (1)
	{
		pthread_mutex_lock(&tbl->mtx_stop);
		if (tbl->state != WAITING)
		{
			pthread_mutex_unlock(&tbl->mtx_stop);
			break ;
		}
		pthread_mutex_unlock(&tbl->mtx_stop);
		usleep(500);
	}
	if (tbl->state == ABORT)
		return (false);
	return (true);
}

bool	check_flag_stop_safe(t_table *tbl)
{
	pthread_mutex_lock(&tbl->mtx_stop);
	if (tbl->is_stop)
	{
		pthread_mutex_unlock(&tbl->mtx_stop);
		return (true);
	}
	pthread_mutex_unlock(&tbl->mtx_stop);
	return (false);
}

void	lock_dgls_ascending(t_dongle *left, t_dongle *right)
{
	if (left->id < right->id)
	{
		pthread_mutex_lock(&left->mtx_dgl);
		pthread_mutex_lock(&right->mtx_dgl);
	}
	else
	{
		pthread_mutex_lock(&right->mtx_dgl);
		pthread_mutex_lock(&left->mtx_dgl);
	}
	return ;
}
