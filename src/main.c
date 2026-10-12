/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/12 11:19:51 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	error_exit(int status);
static int	free_all_exit(pthread_t *threads, t_coder *coders, int status);

// bool	process_routine(t_coder *coder)
// {
// 	int	status;

// 	status = 0;
// 	status = fprintf(stdout, "coder[%d] said \"I love chicken\"\n", coder->id);
// 	if (status < 0)
// 		return (false);
// 	return (true);
// }

// //whether success or failed, free will always occur in main function
// bool	thread_routine(pthread_t *thread, t_coder *coders, t_args_value *args)
// {
// 	bool	*thds_return;
// 	int		i;

// 	i = 0;
// 	while (i < args->number_of_coders)
// 	{
// 		if (pthread_create(&thread[i], NULL, process_routine, coders->id) != 0)
// 			return (false);
// 		i++;
// 		coders++;
// 	}
// 	while (i < args->number_of_coders)
// 	{
// 		// pthread_join 2nd param: store return value of pthread_create's third param
// 		// may process_routine function need return vlaue of <T/F status>
// 		thds_return = false;
// 		if (pthread_join(thread[i], &thds_return) != 0)
// 			return (false);
// 		i++;
// 	}
// 	return (true);
// }

int	main(int argc, char **argv)
{
	t_args_value	args;
	pthread_t		*threads;
	t_coder			*coders;

	threads = NULL;
	coders = NULL;
	if (!parse_store_args(argc, argv, &args))
		return (error_exit(EXIT_FAILURE));
	if (!alloc_thd_ids(&threads, args.number_of_coders))
		return (EXIT_FAILURE);
	if (!init_coders(&coders, args.number_of_coders))
		return (free_all_exit(threads, coders, EXIT_SUCCESS));
	// if (!thread_routine())
	// {
	// 	//free_all();
	// 	return (EXIT_FAILURE);
	// }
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
