/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/12 17:16:38 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	error_exit(int status);
static int	free_all_exit(pthread_t *threads, t_coder *coders, int status);

int	main(int argc, char **argv)
{
	t_args		args;
	pthread_t	*threads;
	t_coder		*coders;

	threads = NULL;
	coders = NULL;
	if (!parse_store_args(argc, argv, &args))
		return (error_exit(EXIT_FAILURE));
	if (!alloc_thd_ids(&threads, args.number_of_coders))
		return (EXIT_FAILURE);
	if (!init_coders(&coders, args.number_of_coders, threads))
		return (free_all_exit(threads, coders, EXIT_SUCCESS));
	if (!thread_routine(&threads, &coders, &args))
		return (free_all_exit(threads, coders, EXIT_FAILURE));
	if (!thread_join(&threads, &args))
		return (free_all_exit(threads, coders, EXIT_FAILURE));
	return (free_all_exit(threads, coders, EXIT_SUCCESS));
}

static int	error_exit(int status)
{
	fprintf(stderr, "Error: Invalid parameter\n");
	return (status);
}

static int	free_all_exit(pthread_t *threads, t_coder *coders, int status)
{
	if (threads != NULL)
		free(threads);
	if (coders != NULL)
		free(coders);
	return (status);
}
