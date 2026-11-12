/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/11/12 21:28:50 by soyamagu         ###   ########.fr       */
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
# define THRED_ERROR "Error: failed when running multi threads\n"
# define ERROR -1
# define SUCCESS 0
# define TABLE_MTX_NUM 2

# define GET_DONGLE "get dongle"
# define COMPILE "compile"
# define DEBUG "debug"
# define REFACTOR "refactor"
# define BURNOUT "burn out"

// parse.c
bool		parse_store_args(int argc, char **argv, t_args *args);

// init_struct.c;
bool		init_sim_data(t_table *tbl, t_args *args, t_coder **cdrs, t_dongle **dgls);
// bool		init_coders(t_coder **cdrs, t_dongle *dgls, t_table *tbl, int size);
// void		init_table(t_table *tbl, t_args *args, t_coder *cdrs, t_dongle *dgls);
// bool		init_dongles(t_dongle **dgls, int size);

// init_destroy_mtx.c
int			init_mtxs(t_table *tbl, t_dongle *dgls, int size);
void		destroy_mtxs(t_table *tbl, t_dongle *dgls, int initialized);

// thread_run.c
bool		thread_routine(t_coder **cdrs, t_args *args, t_table *tbl);
// bool		thread_join(t_coder *cdrs, t_args *args);

// thread_helper.c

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
