/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 05:14:58 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/19 02:09:10 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef enum e_args_i		t_args_i;
typedef struct s_args		t_args;
typedef struct s_heap		t_heap;
typedef struct s_coder		t_coder;
typedef struct s_dongle		t_dongle;
typedef struct s_request	t_request;
typedef struct s_table		t_table;

typedef enum e_args_i
{
	NUM_CODERS = 1,
	TIME_BURNOUT,
	TIME_COMPILE,
	TIME_DEBUG,
	TIME_REFACTOR,
	REQUIRED_COMPILES,
	DONGLE_COOLDOWN,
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

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	t_dongle	*dgl_left;
	t_dongle	*dgl_right;
	long long	last_compile_start;
	int			compile_count;
	t_table		*table;
}				t_coder;

typedef struct s_request
{
	// t_coder	*coder;
	// int		rank;
	// t_coder		*coder;
	// long long	deadline;
}			t_request;

typedef struct s_heap
{
	t_request	queue[2];
	int			size;
}			t_heap;

typedef struct s_dongle
{
	int				id;
	bool			is_used;
	long long		ready_at;
	t_heap			heap;
	pthread_mutex_t	mtx_dgl;
}			t_dongle;

typedef struct s_table
{
	t_args			*args;
	t_coder			*coders;
	t_dongle		*dongles;
	long long		start_time;
	bool			is_stop;
	pthread_mutex_t	mtx_stop;
	pthread_mutex_t	mtx_count;
	pthread_mutex_t	mtx_log;
}				t_table;

#endif
