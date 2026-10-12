/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/12 11:19:51 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef enum e_args_i
{
	NUM_CODERS = 1,
	TIME_BURNOUT,
	TIME_COMPILE,
	TIME_DEBUG,
	TIME_REFACTOR,
	REQUIRED_COMPILES,
	DOGLE_COOLDOWN,
	SCHEDULER
}			t_args_i;

typedef struct s_args_value
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
	//doungle info
}			t_args_value;

// typedef struct s_shared
// {
// 	int				count;
// 	int				finished;
// 	pthread_mutex_t	mutex;
// }	t_shared;

typedef struct s_coder
{
	int		id;
	// t_shared	*shared;
}			t_coder;

// typedef struct s_tables
// {
// 	t_coder	*coders;
// }			t_tables;

// parse.c
bool		parse_store_args(int argc, char **argv, t_args_value *args);

// utils.c
bool		ft_isdigit(int c);

// pthread_t	*alloc_thd_ids(int coders);
bool		alloc_thd_ids(pthread_t **threads, int size);
bool		init_coders(t_coder **coders, int size);

#endif