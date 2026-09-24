/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 08:39:58 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/25 00:45:38 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	parse_args(int argc, char **argv)
{
	size_t	i;
	int		num;

	i = 0;
	if (argc != 9)
		return (false);
	i++;
	while (i <= 7)
	{
		num = check_convert_num(argv[i]);
		if (num <= 0)
			return (false);

		i++;
	}
	if (!(strcmp(argv[8], "fifo") == 0 || strcmp(argv[8], "edf") == 0))
		return (false);
	printf("arg[%zu]: %s\n", i, argv[i]);
	return (true);
}

int	main(int argc, char **argv)
{
	if (!parse_args(argc, argv))
	{
		printf("Error\n");
		return (1);
	}
	return (0);
}
