/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 21:38:01 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/19 01:56:34 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//check whether the charactor is digit
bool	ft_isdigit(const int c)
{
	return (c >= '0' && c <= '9');
}

int	get_times_ms(void)
{
	//t_ooo のように型名として定義されていない場合、変数宣言時の方はどう記述するべきなのか
	struct timeval	time;
	long			currtime;

	//add if condition / gettimeofday() failed
	gettimeofday(&time, NULL);
	currtime = (int)((time.tv_sec * (long)1000) + (time.tv_usec / (long)1000));
	return (currtime);
}

// int	main(void)
// {
// 	int	currtime;

// 	currtime = get_times_ms();
// 	printf("%d\n", currtime);
// 	return (0);
// }
