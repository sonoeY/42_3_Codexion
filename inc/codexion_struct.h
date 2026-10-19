/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion_struct.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 05:14:58 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/20 05:23:27 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_STRUCT_H
# define CODEXION_STRUCT_H

typedef enum e_args_i	t_args_i;
typedef struct s_args	t_args;
// typedef struct s_dongle;
typedef struct s_coder	t_coder;
typedef struct s_system	t_system;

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
}				t_args_i;

typedef struct s_args
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	char		*scheduler;
}				t_args;

// typedef struct s_dongle
// {
// 	int				id;
// 	int				last_released;
// 	// t_request		next_dongle;
// 	pthread_mutex_t	mutex;
// }			t_dongle;

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	// t_dongle	*dongle_left;
	// t_dongle	*dongle_right;
	int			last_compile_start;
	t_system	*system;
}				t_coder;

typedef struct s_system
{
	t_args		*args;
	t_coder		*coders;
	// t_dongle	*dongles;
	long long	start_time;
	bool		stop;
}				t_system;

#endif