/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 21:38:01 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/20 00:15:18 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// check whether the charactor is digit
bool	ft_isdigit(const int c)
{
	return (c >= '0' && c <= '9');
}

long long	get_time_ms(void)
{
	struct timeval	time;
	long long		curr;
	int				ret;

	ret = gettimeofday(&time, NULL);
	if (ret < 0)
	{
		//status = false;
		return (ERROR);
	}
	curr = (time.tv_sec * (long long)1000) + (time.tv_usec / (long long)1000);
	return (curr);
}

long long	get_tgap_ms(long long init_time)
{
	long long		curr;
	int				ret;

	curr = get_time_ms();
	if (curr < 0)
		return (ERROR);
	return (curr - init_time);
}

// int main(void)
// {
// 	int	init_time;

// 	init_time = get_time_ms();
// 	printf("%d\n", init_time);
// 	printf("%d\n", get_tgap_ms(init_time));
// 	return (0);
// }
