/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/12/06 04:33:25 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_error(char *error, int status);
static void	free_all(t_coder *cdrs, t_dongle *dgls);
static int	free_exit(t_coder *cdrs, t_dongle *dgls, char *error, int status);

int	main(int argc, char **argv)
{
	t_args		args;
	t_table		table;
	t_coder		*coders;
	t_dongle	*dgls;
	int			init_mtx_i;

	coders = NULL;
	dgls = NULL;
	if (!parse_store_args(argc, argv, &args))
		return (print_error(PARSE_ERROR, EXIT_FAILURE));
	if (!set_table(&table, &args, &coders, &dgls))
		return (free_exit(coders, dgls, INITS_ERROR, EXIT_FAILURE));
	init_mtx_i = init_mtxs(&table, dgls, args.number_of_coders);
	if (init_mtx_i != (args.number_of_coders + TABLE_MTX_NUM))
	{
		destroy_mtxs(&table, dgls, init_mtx_i);
		return (free_exit(coders, dgls, INITS_ERROR, EXIT_FAILURE));
	}
	if (!thread_routine(&coders, &args, &table))
	{
		destroy_mtxs(&table, dgls, init_mtx_i);
		return (free_exit(coders, dgls, THREAD_ERROR, EXIT_FAILURE));
	}
	destroy_mtxs(&table, dgls, init_mtx_i);
	return (free_exit(coders, dgls, NULL, EXIT_SUCCESS));
}

static int	print_error(char *error, int status)
{
	fprintf(stderr, "%s", error);
	return (status);
}

static void	free_all(t_coder *cdrs, t_dongle *dgls)
{
	if (cdrs)
		free(cdrs);
	if (dgls)
		free(dgls);
}

static int	free_exit(t_coder *cdrs, t_dongle *dgls, char *error, int status)
{
	free_all(cdrs, dgls);
	if (error)
		return (print_error(error, status));
	return (status);
}
