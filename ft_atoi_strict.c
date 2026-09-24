/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_strict.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/25 06:44:54 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/25 06:48:20 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	check_convert_num(char *str)
{
	//is_valid_str(str) --> error: "" or !(is_digit_only)
	//atoi_convert --> on success: positive integer, on failed: 0
}

static bool	is_digit_only(const char *nptr, size_t i)
{
	while (nptr[i])
	{
		if (!ft_isdigit(nptr[i]))
			return (false);
		i++;
	}
	return (true);
}

// int	main(int argc, char **argv)
// {
// 	int	i = 0;

// 	if (argc != 9)
// 	{
// 		printf("Error\n");
// 		return (1);
// 	}
// 	i++;
// 	while (argv[i])
// 	{
// 		printf("argv[%d]: %d\n", i, ft_atoi_strict(argv[i]));
// 		i++;
// 	}
// 	return (0);
// }