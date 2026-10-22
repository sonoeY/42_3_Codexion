/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/22 13:58:41 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	error_exit(char *error_type, int status);
static int	free_all_exit(t_coder *coders, int status);

int	main(int argc, char **argv)
{
	t_args		args;
	t_coder		*coders;
	t_dongle	*dongles;
	t_simulator	simulator;
	// int			res;

	coders = NULL;
	dongles = NULL;
	if (!parse_store_args(argc, argv, &args))
		return (error_exit(PARSE_ERROR, EXIT_FAILURE));
	init_simulator(&simulator, &args);
	if (!init_dongles(&dongles, args.number_of_coders))
		return (error_exit(INIT_ERROR, EXIT_FAILURE));
	if (!init_coders(&coders, &dongles, &simulator, args.number_of_coders))
		return (free_all_exit(coders, EXIT_FAILURE));
	simulator.coders = coders;
	if(pthread_mutex_init(&simulator.print_mutex, NULL) != 0)
		return (free_all_exit(coders, EXIT_FAILURE)); // destroy
	if (!thread_routine(&coders, &args))
		return (free_all_exit(coders, EXIT_FAILURE)); // destroy
	if (!thread_join(coders, &args))
		return (free_all_exit(coders, EXIT_FAILURE)); // destroy
	if(pthread_mutex_destroy(&simulator.print_mutex) != 0)
		return (free_all_exit(coders, EXIT_FAILURE)); // destroy
	return (free_all_exit(coders, EXIT_SUCCESS));
}

// int main(int argc, char **argv)
// {
// 	t_args args;
// 	pthread_t *threads;
// 	t_coder *coders;

// 	coders = NULL;
// 	if (!parse_store_args(argc, argv, &args))
// 		return(error_exit(PARSE_ERROR, EXIT_FAILURE));
// 	threads = alloc_thd_ids(threads, args.number_of_coders);
// 	if (!threads)
// 		return (EXIT_FAILURE);
// 	if (!init_coders(&coders, args.number_of_coders, threads))
// 		return (free_all_exit(threads, coders, EXIT_SUCCESS));
// 	if (!thread_routine(&threads, &coders, &args))
// 		return (free_all_exit(threads, coders, EXIT_FAILURE));
// 	if (!thread_join(&threads, &args))
// 		return (free_all_exit(threads, coders, EXIT_FAILURE));
// 	return (free_all_exit(threads, coders, EXIT_SUCCESS));
// }

static int	error_exit(char *error_type, int status)
{
	fprintf(stderr, "%s", error_type);
	return (status);
}

static int	free_all_exit(t_coder *coders, int status)
{
	if (coders != NULL)
		free(coders);
	return (status);
}
