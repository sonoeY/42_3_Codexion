/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:42 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/27 20:40:00 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdlib.h>
# include <stdbool.h>
# include <string.h>
# include <stdio.h>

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
}	t_args_i;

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
}	t_args_value;

// typedef struct s_shared
// {
// 	int				count;
// 	int				finished;
// 	pthread_mutex_t	mutex;
// }	t_shared;

// typedef struct s_coder
// {
// 	int			id;
// 	t_shared	*shared;
// }	t_coder;

bool	parse_store_args(int argc, char **argv, t_args_value *args);

bool	ft_isdigit(int c);
int		ft_isspace(int c);

// int	ft_isdigit(int c);

#endif