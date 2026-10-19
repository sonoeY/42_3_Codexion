/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/20 05:23:14 by soyamagu         ###   ########.fr       */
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
# define ERROR -1

// parse.c
bool			parse_store_args(int argc, char **argv, t_args *args);

// utils.c
bool			ft_isdigit(int c);
long long		get_time_ms(void);
long long		get_tgap_ms(long long init_time);

// init.c;
bool			init_coders(t_coder **coders, t_system *system, int size);
void			init_system(t_system *system, t_args *args);

// pthread.c
bool			thread_routine(t_coder **coders, t_args *args);
bool			thread_join(t_coder *coders, t_args *args);

#endif
