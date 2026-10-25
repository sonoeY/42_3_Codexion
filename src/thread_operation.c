/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_operation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 17:32:56 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/25 22:59:25 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// bool	run_get_dgl(long long time_st, int id, t_dongle d_left, t_dongle d_right)
// {
// 	int	res;

// 	res = printf("%lld %d attempt to access dongle %d & %d\n", get_tgap_ms(time_st), id, d_left.id, d_right.id);
// 	if (res < 0)
// 		return (false);
// 	return (true);
// }

bool	run_compile(long long time_st, int id)
{
	int	res;

	// coder->last_compile_start = get_tgap_ms(time_st);
	res = printf("%lld %d is compiling\n", get_tgap_ms(time_st), id);
	if (res < 0)
		return (false);
	return (true);
}

bool	run_debug(long long time_st, int id)
{
	int	res;

	res = printf("%lld %d is debugging\n", get_tgap_ms(time_st), id);
	if (res < 0)
		return (false);
	return (true);
}

bool	run_refactor(long long time_st, int id)
{
	int	res;

	res = printf("%lld %d is refactoring\n", get_tgap_ms(time_st), id);
	if (res < 0)
		return (false);
	return (true);
}
