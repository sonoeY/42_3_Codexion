/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/24 21:38:01 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/10 22:45:27 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//check whether the charactor is digit
bool	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

//memory allocate for the number of threads
pthread_t	*allcate_thd(t_args_value *args)
{
	pthread_t	*new;

	new = malloc(sizeof(pthread_t) * (args->number_of_coders));
	if (!new)
		return (NULL);
	return (new);
}
