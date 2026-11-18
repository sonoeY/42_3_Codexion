/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/19 02:06:19 by soyamagu         ###   ########.fr       */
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
# include "struct.h"

# define PARSE_ERROR "Error: Invalid parameter\n"
# define INITS_ERROR "Error: failed when initializing struct or mutex\n"
# define THREAD_ERROR "Error: failed when running multi threads\n"
# define ERROR -1
# define SUCCESS 0
# define TABLE_MTX_NUM 3

# define GET_DONGLE "get dongle"
# define COMPILE "compile"
# define DEBUG "debug"
# define REFACTOR "refactor"
# define BURNOUT "burn out"

// parse.c
bool		parse_store_args(int argc, char **argv, t_args *args);

// init_struct.c;
bool		set_table(t_table *tbl, t_args *args, t_coder **cdrs, t_dongle **dgls);

// init_destroy_mtx.c
int			init_mtxs(t_table *tbl, t_dongle *dgls, int size);
void		destroy_mtxs(t_table *tbl, t_dongle *dgls, int initialized);

// thread_run.c
bool		thread_routine(t_coder **cdrs, t_args *args, t_table *tbl);

// thread_coder_routine.c
void		*monitor_routine(void *arg);
void		*coder_routine(void *arg);
void		*solo_routine(void *arg);

// // thread_dongles.c
// bool		acquire_dongles(t_coder *coder);
// void		release_dongles(t_coder *coder);

// // dongle_queue.c
// void		queue_request(t_heap *heap, t_request request, bool edf);
// void		remove_request(t_heap *heap, t_coder *coder);

// thread_log.c
bool		run_compile(t_coder *coder, char *act, t_table *tbl, int id);
bool		run_debug(char *act, t_table *tbl, int id);
bool		run_refactor(char *act, t_table *tbl, int id);
int			print_log_safe(char *act, t_table *tbl, int id);

// utils.c
bool		ft_isdigit(int c);
long long	get_time_ms(void);
long long	get_diff_ms(long long init_time);
bool		check_flag_stop_safe(t_table *tbl);

#endif
