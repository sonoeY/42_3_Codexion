/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/24 07:16:03 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_error(int fd);

int	parse_args(int argc, char **argv, t_inputs *inputs)
{
	size_t	i;
	int		temp;

	if (argc != 9)
		return (1);
	i = 1;
	while (i <= 7)
	{
		//数字だけか（文字ｘ）| is_digit(argv[i])
		// intにできるか | temp = atoi(argv[i])
		//適切な値の範囲かどうか（0より大きいかどうか）| if (temp > 0)
		i++;
	}
	if (!(strcmp(argv[8], "fifo") || strcmp(argv[8], "edf")))
		return (1);
	// set argv[8] into *inputs
	return (0);
}

int	main(int argc, char **argv)
{
	t_inputs	*inputs;

	// parse して値を格納し出力する
	if (!parse_args(argc, argv, &inputs))
		return (1);
	return (0);
}

static int	print_error(int fd)
{
	fprintf(stderr, "Error\n");
	return (fd);
}
