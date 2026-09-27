/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/27 21:19:09 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_parse_error(int fd);

// void	print_dataset(t_args_value *args)
// {
// 	int 			i = NUM_CODERS;
// 	int				n = 0;

// 	while (i <= DOGLE_COOLDOWN)
// 	{
// 		if (i == NUM_CODERS)
// 			n = args->number_of_coders;
// 		if (i == TIME_BURNOUT)
// 			n = args->time_to_burnout;
// 		if (i == TIME_COMPILE)
// 			n = args->time_to_compile;
// 		if (i == TIME_DEBUG)
// 			n = args->time_to_debug;
// 		if (i == TIME_REFACTOR)
// 			n = args->time_to_refactor;
// 		if (i == REQUIRED_COMPILES)
// 			n = args->number_of_compiles_required;
// 		if (i == DOGLE_COOLDOWN)
// 			n = args->dongle_cooldown;
// 		printf("[%d]: %d\n", i, n);
// 		i++;
// 	}
// 	if (i == SCHEDULER)
// 		printf ("[%d]: %s\n", i, args->scheduler);
// 	return ;
// }

int	main(int argc, char **argv)
{
	t_args_value	args;

	// parse して値を格納
	if (!parse_store_args(argc, argv, &args))
		return (print_parse_error(EXIT_FAILURE));
	// print_dataset(&args);
	return (EXIT_SUCCESS);
}

static int	print_parse_error(int fd)
{
	fprintf(stderr, "Error: Invalid parameter\n");
	return (fd);
}
