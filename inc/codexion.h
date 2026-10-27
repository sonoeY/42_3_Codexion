/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/28 00:20:20 by soyamagu         ###   ########.fr       */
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
# include "codexion_struct.h"

# define PARSE_ERROR "Error: Invalid parameter\n"
# define INIT_ERROR "Error: Dongle initialization is failed\n"
# define CLEANUP_ERROR "Error: Mutex destruction is failed\n"
# define ERROR -1

// parse.c
bool			parse_store_args(int argc, char **argv, t_args *args);

// utils.c
bool			ft_isdigit(int c);
long long		get_time_ms(void);
long long		get_diff_ms(long long init_time);

// init.c;
bool			init_coders(t_coder **coders, t_dongle *dongles, t_simulator *sim, int size);
void			init_simulator(t_simulator *sim, t_args *args, t_coder *coders, t_dongle *dongles);
bool			init_dongles(t_dongle **dongles, int size);

// pthread.c
bool			thread_routine(t_coder **coders, t_args *args);
bool			thread_join(t_coder *coders, t_args *args);

// thread_operation
// bool			run_get_dgl(long long time_st, int id, t_dongle d_left, t_dongle d_right);
bool			run_compile(long long time_diff, int id);
bool			run_debug(long long time_st, int id);
bool			run_refactor(long long time_st, int id);

#endif
