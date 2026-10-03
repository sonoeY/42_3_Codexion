/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 08:39:58 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/04 04:00:21 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_convert_num(const char *str, bool *status);
static bool	is_digit_only(const char *nptr);
static bool	is_overflow(const char *nptr);
static void	store_num_args(size_t i, int value, t_args_value *args);
// static void	store_str_args(size_t i, char *value, t_args_value *args);

bool	parse_store_args(int argc, char **argv, t_args_value *args)
{
	size_t	i;
	int		num;
	bool	status;

	if (argc != 9)
		return (false);
	i = NUM_CODERS;
	while (i <= DOGLE_COOLDOWN)
	{
		status = true;
		num = check_convert_num(argv[i], &status);
		if (!status)
			return (false);
		store_num_args(i, num, args);
		i++;
	}
	if (!(strcmp(argv[SCHEDULER], "fifo") == 0
			|| strcmp(argv[SCHEDULER], "edf") == 0))
		return (false);
	args->scheduler = argv[SCHEDULER];
	return (true);
}

//store argv 8
// static void	store_str_args(size_t i, char *value, t_args_value *args)
// {
// 	if (i == SCHEDULER)
// 		args->scheduler = value;
// 	return ;
// }

//store argv 1-7
static void	store_num_args(size_t i, int value, t_args_value *args)
{
	if (i == NUM_CODERS)
		args->number_of_coders = value;
	if (i == TIME_BURNOUT)
		args->time_to_burnout = value;
	if (i == TIME_COMPILE)
		args->time_to_compile = value;
	if (i == TIME_DEBUG)
		args->time_to_debug = value;
	if (i == TIME_REFACTOR)
		args->time_to_refactor = value;
	if (i == REQUIRED_COMPILES)
		args->number_of_compiles_required = value;
	if (i == DOGLE_COOLDOWN)
		args->dongle_cooldown = value;
	return ;
}

// (return) positive -> converted integer | 0 or negative -> 0
static int	check_convert_num(const char *str, bool *status)
{
	int	num;

	num = 0;
	if (!is_digit_only(str) || is_overflow(str))
	{
		*status = false;
		return (num);
	}
	num = atoi(str);
	return (num);
}

static bool	is_overflow(const char *nptr)
{
	long long		num;
	long long		d;
	size_t			i;

	num = 0;
	i = 0;
	while (nptr[i])
	{
		d = nptr[i] - '0';
		if (num > (INT_MAX - d) / 10)
			return (true);
		num = (num * 10) + d;
		i++;
	}
	return (false);
}

// check the str has digit only. (return) null only or other char -> false
static bool	is_digit_only(const char *nptr)
{
	int	i;

	i = 0;
	if (!nptr[i])
		return (false);
	while (nptr[i])
	{
		if (!ft_isdigit(nptr[i]))
			return (false);
		i++;
	}
	return (true);
}
