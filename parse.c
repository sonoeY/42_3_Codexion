/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 08:39:58 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/27 19:33:42 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

unsigned int	check_convert_num(char *str);
static bool		is_digit_only(const char *nptr);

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
	// printf("arg[%zu]: %s\n", i, argv[i]);
	return (true);
}

unsigned int	check_convert_num(char *str)
{
	unsigned int	num;

	num = 0;
	if (!is_digit_only(str))
	{
		return (num);
	}
	num = atoi(str);
	return (num);

}

// check the str has digit only. null, on error -> false
static bool	is_digit_only(const char *nptr)
{
	int	i;

	i = 0;
	if (!nptr[i])
		return (false);
	while (nptr[i])
	{
		if (!ft_isdigit(nptr[i]))
			return (false);
		i++;
	}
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
