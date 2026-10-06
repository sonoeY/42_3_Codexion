/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/06 22:45:40 by soyamagu         ###   ########.fr       */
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

void	*process_routine()


int	main(int argc, char **argv)
{
	t_args_value	args;
	pthread_t		thread;
	void			*result;

	if (!parse_store_args(argc, argv, &args))
		return (print_parse_error(EXIT_FAILURE));
	// start_routine
	if (pthread_create(&thread, NULL, process_routine, &args) != 0)
		return (print_parse_error(EXIT_FAILURE));
	// result == return value of pthread_create's third param
	if (pthread_join(thread, &result) != 0)
		return (print_parse_error(EXIT_FAILURE));
	return (EXIT_SUCCESS);
}

static int	print_parse_error(int fd)
{
	fprintf(stderr, "Error: Invalid parameter\n");
	return (fd);
}
