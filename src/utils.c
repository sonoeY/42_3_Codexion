/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 21:38:01 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/23 21:37:53 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// check whether the charactor is digit
bool	ft_isdigit(const int c)
{
	return (c >= '0' && c <= '9');
}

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

bool	check_flag_stop_safe(t_table *tbl)
{
	pthread_mutex_lock(&tbl->mtx_stop);
	if (tbl->is_stop == true)
	{
		pthread_mutex_unlock(&tbl->mtx_stop);
		return (true);
	}
	pthread_mutex_unlock(&tbl->mtx_stop);
	return (false);
}
