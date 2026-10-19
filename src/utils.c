/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 21:38:01 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/19 20:34:17 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//check whether the charactor is digit
bool	ft_isdigit(const int c)
{
	return (c >= '0' && c <= '9');
}

int	get_time_ms(void)
{
	//t_ooo のように型名として定義されていない場合、変数宣言時の方はどう記述するべきなのか
	struct timeval	time;
	long			currtime;

	//add if condition / gettimeofday() failed
	gettimeofday(&time, NULL);
	currtime = (int)((time.tv_sec * (long)1000) + (time.tv_usec / (long)1000));
	return (currtime);
}

int	get_tgap_ms(int init_time)
{
	return (get_time_ms() - init_time);
}

// int main(void)
// {
// 	int	init_time;

// 	init_time = get_time_ms();
// 	printf("%d\n", init_time);
// 	printf("%d\n", get_tgap_ms(init_time));
// 	return (0);
// }
