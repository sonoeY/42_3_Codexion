/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ___test_cond.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 00:55:59 by soyamagu          #+#    #+#             */
/*   Updated: 2026/09/29 00:56:37 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>

pthread_mutex_t	mutex;
pthread_cond_t	cond;

int				ready = 0;

void	*worker(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&mutex);
	while (ready == 0)
		pthread_cond_wait(&cond, &mutex);
	printf("worker: 処理を開始します\n");
	pthread_mutex_unlock(&mutex);
	return (NULL);
}

int	main(void)
{
	pthread_t thread;

	pthread_mutex_init(&mutex, NULL);
	pthread_cond_init(&cond, NULL);

	pthread_create(&thread, NULL, worker, NULL);

	pthread_mutex_lock(&mutex);

	ready = 1;

	pthread_cond_signal(&cond);

	pthread_mutex_unlock(&mutex);

	pthread_join(thread, NULL);

	pthread_cond_destroy(&cond);
	pthread_mutex_destroy(&mutex);

	return (0);
}
