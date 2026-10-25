/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/25 23:23:30 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	error_exit(char *error_type, int status);
static int	free_all_exit(t_coder *coders, t_dongle *dongles, int status);
static int	destroy_all_exit(pthread_mutex_t *mtx, t_coder *coders, t_dongle *dongles, int status);

int	main(int argc, char **argv)
{
	t_args		args;
	t_coder		*coders;
	t_dongle	*dongles;
	t_simulator	sim;

	coders = NULL;
	dongles = NULL;
	if (!parse_store_args(argc, argv, &args))
		return (error_exit(PARSE_ERROR, EXIT_FAILURE));
	if (!init_dongles(&dongles, args.number_of_coders))
		return (error_exit(INIT_ERROR, EXIT_FAILURE));
	if (!init_coders(&coders, dongles, &sim, args.number_of_coders))
		return (free_all_exit(coders, dongles, EXIT_FAILURE));
	init_simulator(&sim, &args, coders, dongles);

	if (pthread_mutex_init(&sim.mtx_print, NULL) != 0)
		return (free_all_exit(coders, dongles, EXIT_FAILURE));
	if (pthread_mutex_init(&dongles->mtx_dgl, NULL) != 0)
		return (free_all_exit(coders, dongles, EXIT_FAILURE));
	if (!thread_routine(&coders, &args))
	{
		//　thread 生成・処理停止
		// threadがどこまで生成されたか　を知る必要がある。
		thread_join(coders, &args);
		return (destroy_all_exit(&sim.mtx_print, coders, dongles, EXIT_FAILURE));
	}
	if (!thread_join(coders, &args))
	{
		//　thread 処理停止
		return (destroy_all_exit(&sim.mtx_print, coders, dongles, EXIT_FAILURE));
	}
	//It shall be safe to destroy an initialized mutex that is unlocked.
	pthread_mutex_destroy(&sim.mtx_print);
	pthread_mutex_destroy(&dongles->mtx_dgl);
	return (free_all_exit(coders, dongles, EXIT_SUCCESS));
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

static int	free_all_exit(t_coder *coders, t_dongle *dongles, int status)
{
	if (coders)
		free(coders);
	if (dongles)
		free(dongles);
	return (status);
}

static int	destroy_all_exit(pthread_mutex_t *mtx, t_coder *coders, t_dongle *dongles, int status)
{
	//It shall be safe to destroy an initialized mutex that is unlocked.
	pthread_mutex_destroy(&*mtx);
	return (free_all_exit(coders, dongles, status));
}
