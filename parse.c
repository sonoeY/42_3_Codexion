/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 08:39:58 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/24 09:57:58 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// int	ft_isdigit(int c)
// {
// 	if ((c >= '0' && c <= '9'))
// 		return (1);
// 	else
// 		return (0);
// }

int	check_atoi(char *nptr)
{
	int	num;

	num = 0;
	num = atoi(nptr);
	return (num);
}

// int	parse_args(int argc, char **argv)
// {
// 	size_t	i;
// 	int		temp;

// 	if (argc != 9)
// 		return (1);
// 	i = 1;
// 	while (i <= 7)
// 	{
// 		//数字だけか（文字ｘ）| is_digit(argv[i])
// 		// intにできるか | temp = atoi(argv[i])
// 		//適切な値の範囲かどうか（0より大きいかどうか）| if (temp <= 0)
// 		temp = check_atoi(argv[i]);
// 		printf("arg[%zu]: %d\n", i, temp);
// 		i++;
// 	}
// 	if (!(strcmp(argv[8], "fifo") == 0 || strcmp(argv[8], "edf") == 0))
// 		return (1);
// 	// set argv[8] into *inputs
// 	return (0);
// }

int	main(int argc, char **argv)
{
	// size_t	i;
	int		temp;

	if (argc != 2)
		return (1);
	temp = check_atoi(argv[1]);
	printf("arg[1]: %d\n", temp);
	return (0);
}
