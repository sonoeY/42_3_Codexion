/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 11:20:49 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/18 22:44:36 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	init_coders(t_coder **coders, int size)
{
	int			i;

	*coders = malloc(sizeof(t_coder) * size);
	if (!*coders)
		return (false);
	i = 0;
	while (i < size)
	{
		(*coders)[i].id = i + 1;
		// (*coders)[i].dongle_left =
		// (*coders)[i].dongle_right
		(*coders)[i].last_compile_start = 0;
		i++;
	}
	return (true);
}

int	init_times(void)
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

// 	currtime = init_times();
// 	printf("%d\n", currtime);
// 	return (0);
// }
