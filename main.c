/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 21:02:25 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/20 22:33:34 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_error(int fd);

int	main(int argc, char **argv)
{
	// pthread_t	*threads;
	// pthread_t	monitor_thread;
	// t_shared	shared;
	// t_coder		*coders;
	int				coders_total;

	if (argc != REQUIRED_PARAMS)
		return (print_error(1));
	// shared->count = argv[1]
	coders_total = argv[1];
	printf("%d\n", coders_total);
	return (0);
}

static int	print_error(int fd)
{
	fprintf(stderr, "Error\n");
	return (fd);
}
// fprintf(stdout, "stdout: %p\n", stdout->_IO_read_ptr);


// libft使えない
// 引数をintにセットする必要がある
// pthread, struct coders etc... 上限数n が引数で渡す仕組み... malloc -> 連結リスト-> 最後free