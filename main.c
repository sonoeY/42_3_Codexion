/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/24 09:47:58 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_error(int fd);

int	main(int argc, char **argv)
{
	// t_inputs	*inputs;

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
