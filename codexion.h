/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/12/05 19:51:22 by soyamagu         ###   ########.fr       */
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
# include <sys/time.h>
# include <unistd.h>

// Error messages (main.c)
# define PARSE_ERROR "Error: Invalid parameter\n"
# define INITS_ERROR "Error: failed when initializing table\n"
# define THREAD_ERROR "Error: failed when running multi threads\n"

# define ERROR -1
# define SUCCESS 0
# define TABLE_MTX_NUM 2

// Actions list (thread_routine, monitor_routine)
# define GET_DONGLE "get dongle"
# define COMPILE "compile"
# define DEBUG "debug"
# define REFACTOR "refactor"
# define BURNOUT "burn out"

// typedef list
typedef enum e_run_state	t_run_state;
typedef enum e_args_i		t_args_i;
typedef struct s_args		t_args;
typedef struct s_heap		t_heap;
typedef struct s_coder		t_coder;
typedef struct s_dongle		t_dongle;
typedef struct s_request	t_request;
typedef struct s_table		t_table;

// enum for thread generating status
typedef enum e_run_state
{
	WAITING = 0,
	START,
	ABORT
}				t_run_state;

// enum for argv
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

// struct for argv
typedef struct s_args
{
	int			number_of_coders;
	long long	time_to_burnout;
	long long	time_to_compile;
	long long	time_to_debug;
	long long	time_to_refactor;
	int			number_of_compiles_required;
	long long	dongle_cooldown;
	char		*scheduler;
}				t_args;

// struct for coder info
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

// struct for request (dongle>heap>request)
typedef struct s_request
{
	t_coder		*coder;
	long long	deadline;
}			t_request;

// struct for heap (dongle>heap)
typedef struct s_heap
{
	t_request	queue[2];
	int			size;
}			t_heap;

// struct for dongle info
typedef struct s_dongle
{
	int				id;
	bool			is_used;
	long long		ready_at;
	t_heap			heap;
	pthread_mutex_t	mtx_dgl;
}			t_dongle;

// struct for table
typedef struct s_table
{
	t_run_state		state;
	t_args			*args;
	t_coder			*coders;
	t_dongle		*dongles;
	long long		start_ms;
	bool			is_stop;
	pthread_mutex_t	mtx_stop;
	pthread_mutex_t	mtx_log;
}				t_table;

// parse.c
bool		parse_store_args(int argc, char **argv, t_args *args);

// init_struct.c;
bool		set_table(t_table *tbl, t_args *args,
				t_coder **cdrs, t_dongle **dgls);

// init_destroy_mtx.c
int			init_mtxs(t_table *tbl, t_dongle *dgls, int size);
void		destroy_mtxs(t_table *tbl, t_dongle *dgls, int initialized);

// thread_routine.c
bool		thread_routine(t_coder **cdrs, t_args *args, t_table *tbl);

// thread_routine_monitor.c
void		*monitor_routine(void *arg);

// thread_routine_solo.c
void		*solo_routine(void *arg);

// thread_routine_coder.c
void		*coder_routine(void *arg);

// thread_routine_request.c
bool		can_enqueue_request(t_coder *coder, t_dongle *dgl);
void		push_request(t_dongle *dongle, t_request request, bool is_edf);
void		clear_queue_safe(t_dongle *dongle, t_coder *coder);
void		remove_request(t_heap *heap, t_coder *coder);

// thread_log.c
bool		run_compile(t_coder *coder, char *act, t_table *tbl, int id);
bool		run_debug(char *act, t_table *tbl, int id);
bool		run_refactor(char *act, t_table *tbl, int id);
int			print_log_safe(char *act, t_table *tbl, int id);

// utils.c
long long	get_curr_ms(void);
long long	get_diff_ms(long long init_time);
bool		wait_for_start(t_table *tbl);
bool		check_flag_stop_safe(t_table *tbl);
void		lock_dgls_ascending(t_dongle *left, t_dongle *right);

#endif
