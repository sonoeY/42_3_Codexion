#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

typedef struct s_shared
{
	int				count[2];
	int				finished;
	pthread_mutex_t	mutex;
}	t_shared;

typedef struct s_worker
{
	int			id;
	t_shared	*shared;
}	t_worker;

void	*worker(void *arg)
{
	t_worker	*w;
	int			i;

	w = (t_worker *)arg;
	i = 0;
	while (i < 5)
	{
		pthread_mutex_lock(&w->shared->mutex);

		w->shared->count[w->id]++;

		printf("worker %d : %d\n",
			w->id + 1,
			w->shared->count[w->id]);

		pthread_mutex_unlock(&w->shared->mutex);

		usleep(200000);
		i++;
	}

	pthread_mutex_lock(&w->shared->mutex);
	w->shared->finished++;
	pthread_mutex_unlock(&w->shared->mutex);

	return (NULL);
}

void	*monitor(void *arg)
{
	t_shared	*shared;
	int			done;

	shared = (t_shared *)arg;
	done = 0;

	while (!done)
	{
		pthread_mutex_lock(&shared->mutex);

		printf("monitor : worker1=%d worker2=%d\n",
			shared->count[0],
			shared->count[1]);

		if (shared->finished == 2)
			done = 1;

		pthread_mutex_unlock(&shared->mutex);

		usleep(100000);
	}

	return (NULL);
}

int	main(int argc, char **argv)
{
	// pthread_t	threads[2];
	pthread_t	*threads;
	pthread_t	monitor_thread;
	t_shared	shared;
	t_worker	workers[2];

	shared.count[0] = 0;
	shared.count[1] = 0;
	shared.finished = 0;
	pthread_mutex_init(&shared.mutex, NULL);

	workers[0].id = 0;
	workers[0].shared = &shared;
	workers[1].id = 1;
	workers[1].shared = &shared;

	pthread_create(&threads[0], NULL, worker, &workers[0]);
	pthread_create(&threads[1], NULL, worker, &workers[1]);
	pthread_create(&monitor_thread, NULL, monitor, &shared);

	pthread_join(threads[0], NULL);
	pthread_join(threads[1], NULL);
	pthread_join(monitor_thread, NULL);

	pthread_mutex_destroy(&shared.mutex);

	return (0);
}

// 基本的な組み合わせ：
// pthread_mutex_init -> (pthread_create -> pthread_join) -> pthread_mutex_destroy
// pthread_create -> pthread_join
// pthread_mutex_lock -> sharedの中身を参照する -> pthread_mutex_unlock

// コマンドライン引数で要素受け取る必要あり！
//　処理もカウントだけじゃなくて、コンパイルなどの処理にする必要性がありそうだ
