/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/10 22:59:30 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	error_exit(int status);
static int	free_exit(pthread_t *threads, int status);

void	*process_routine(void *)
{
	int	status;

	status = 0;
	status = fprintf(stdout, "I love chicken\n");
	if (status < 0)
		return (NULL);
	return (NULL);
}

bool	thread_routine(pthread_t *thread, t_args_value *args)
{
	t_coder	*coders;
	int		i;


	i = 0;
	while (i < args->number_of_coders)
	{
		if (pthread_create(&thread[i], NULL, process_routine, &args) != 0)
			return (false);
	}
	// result == return value of pthread_create's third param
	while (i < args->number_of_coders)
	{
		if (pthread_join(thread[i], NULL) != 0)
		//free
			return (false);
	}
	return (true);
}


int	main(int argc, char **argv)
{
	t_args_value	args;
	pthread_t		*threads;

	if (!parse_store_args(argc, argv, &args))
		return (error_exit(EXIT_FAILURE));
	threads = allcate_thd(&args);
	if (!threads)
		return (EXIT_FAILURE);
	printf("allocation success!!");
	// if (!thread_routine())
	// {
	// 	//free_all();
	// 	return (EXIT_FAILURE);
	// }
	return (free_exit(threads, EXIT_SUCCESS));
}

static int	error_exit(int status)
{
	fprintf(stderr, "Error: Invalid parameter\n");
	return (status);
}

static int	free_exit(pthread_t *threads, int status)
{
	free(threads);
	return (status);
}
