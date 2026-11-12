/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/12 20:31:19 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	error_exit(char *error_type, int status);
static int	free_error_exit(t_coder *cdrs, t_dongle *dgls, char *error_type, int status);
// static int	free_all_exit(t_coder *coders, t_dongle *dgls, int status);
// static int	destroy_all_exit(pthread_mutex_t *mtx, t_coder *coders, t_dongle *dgls, int status);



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
		return (error_exit(PARSE_ERROR, EXIT_FAILURE));
	if (!init_sim_data(&table, &args, &coders, &dgls))
		return (free_error_exit(coders, dgls, INITS_ERROR, EXIT_FAILURE));
	initialized_mtx = init_mtxs(&table, dgls, args.number_of_coders);
	if (initialized_mtx != (args.number_of_coders + TABLE_MTX_NUM))
		return (free_error_exit(coders, dgls, INITS_ERROR, EXIT_FAILURE));

	if (!thread_routine(&coders, &args))
	{
		destroy_mtxs(&table, dgls, initialized_mtx);
		return (free_error_exit(coders, dgls, THRED_ERROR, EXIT_FAILURE));
	}
	
	// initialized_thd = thread_routine(&coders, &args);
	// {
	// 	thread_join(coders, &args);
	// 	return (destroy_all_exit(&table.mtx_tbl, coders, dgls, EXIT_FAILURE));
	// }
	// if (!thread_join(coders, &args))
	// {
	// 	//　thread 処理停止
	// 	return (destroy_all_exit(&table.mtx_tbl, coders, dgls, EXIT_FAILURE));
	// }
	destroy_mtxs(&table, dgls, initialized_mtx);
	return (free_error_exit(coders, dgls, "success\n", EXIT_SUCCESS));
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

static int	free_error_exit(t_coder *cdrs, t_dongle *dgls, char *error_type, int status)
{
	if (cdrs)
		free(cdrs);
	if (dgls)
		free(dgls);
	return (error_exit(error_type, status));
}

// static int	free_all_exit(t_coder *coders, t_dongle *dgls, int status)
// {
// 	if (coders)
// 		free(coders);
// 	if (dgls)
// 		free(dgls);
// 	return (status);
// }

// static int	destroy_all_exit(pthread_mutex_t *mtx, t_coder *coders, t_dongle *dgls, int status)
// {
// 	//It shall be safe to destroy an initialized mutex that is unlocked.
// 	pthread_mutex_destroy(&*mtx);
// 	return (free_all_exit(coders, dgls, status));
// }
