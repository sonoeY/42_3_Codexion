/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/22 22:15:34 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	escape(char *error, int status);
static int	free_escape(t_coder *cdrs, t_dongle *dgls, char *error, int status);

int	main(int argc, char **argv)
{
	t_args		args;
	t_table		table;
	t_coder		*coders;
	t_dongle	*dgls;
	int			initialized_mtx;

	coders = NULL;
	dgls = NULL;
	if (!parse_store_args(argc, argv, &args))
		return (escape(PARSE_ERROR, EXIT_FAILURE));
	if (!set_table(&table, &args, &coders, &dgls))
		return (free_escape(coders, dgls, INITS_ERROR, EXIT_FAILURE));
	initialized_mtx = init_mtxs(&table, dgls, args.number_of_coders);
	if (initialized_mtx != (args.number_of_coders + TABLE_MTX_NUM))
	{
		destroy_mtxs(&table, dgls, initialized_mtx);
		return (free_escape(coders, dgls, INITS_ERROR, EXIT_FAILURE));
	}
	if (!thread_routine(&coders, &args, &table))
	{
		destroy_mtxs(&table, dgls, initialized_mtx);
		return (free_escape(coders, dgls, THREAD_ERROR, EXIT_FAILURE));
	}
	destroy_mtxs(&table, dgls, initialized_mtx);
	return (free_escape(coders, dgls, NULL, EXIT_SUCCESS));
}

static int	escape(char *error, int status)
{
	fprintf(stderr, "%s", error);
	return (status);
}

static int	free_escape(t_coder *cdrs, t_dongle *dgls, char *error, int status)
{
	if (cdrs)
		free(cdrs);
	if (dgls)
		free(dgls);
	if (error)
		return (escape(error, status));
	return (status);
}

// int main(int argc, char **argv)
// {
// 	t_args args;
// 	pthread_t *threads;
// 	t_coder *coders;

// 	coders = NULL;
// 	if (!parse_store_args(argc, argv, &args))
// 		return(escape(PARSE_ERROR, EXIT_FAILURE));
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
