/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_operation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 17:32:56 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/25 18:20:05 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	run_compile(long long time, int id)
{
	int	res;

	res = printf("%lld %d is compiling\n", time, id);
	if (res < 0)
		return (false);
	return (true);
}


// printf("%lld %d attempt to access dongle %d & %d\n", get_tgap_ms(init_time), coder->id, coder->dongle_left->id, coder->dongle_right->id);
// pthread_mutex_unlock(&coder->simulator->print_mutex);
	// pthread_mutex_lock(&coder->simulator->print_mutex);
	// // printf("%lld %d is compiling\n", get_tgap_ms(init_time), coder->id);
	// pthread_mutex_unlock(&coder->simulator->print_mutex);
// usleep((coder->simulator->args->time_to_compile) * 1000);
// pthread_mutex_lock(&coder->simulator->print_mutex);
// printf("%lld %d is debugging\n", get_tgap_ms(init_time), coder->id);
// pthread_mutex_unlock(&coder->simulator->print_mutex);
// usleep((coder->simulator->args->time_to_debug) * 1000);
// pthread_mutex_lock(&coder->simulator->print_mutex);
// printf("%lld %d is refactoring\n", get_tgap_ms(init_time), coder->id);
// pthread_mutex_unlock(&coder->simulator->print_mutex);
// usleep((coder->simulator->args->time_to_refactor) * 1000);