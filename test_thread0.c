// #include <pthread.h>
// #include <stdio.h>
// #include <string.h>

// static void	*worker(void *arg)
// {
// 	int	*value;

// 	value = (int *)arg;
// 	*value += 10;
// 	return (arg);
// }

// int	main(void)
// {
// 	pthread_t	thread;
// 	int			value;
// 	int			ret;
// 	void		*result;

// 	value = 32;
// 	printf("PASS: value = %d\n", value);
// 	ret = pthread_create(&thread, NULL, worker, &value);
// 	if (ret != 0)
// 	{
// 		fprintf(stderr, "pthread_create: %s\n", strerror(ret));
// 		return (1);
// 	}
// 	ret = pthread_join(thread, &result);
// 	if (ret != 0)
// 	{
// 		fprintf(stderr, "pthread_join: %s\n", strerror(ret));
// 		return (1);
// 	}
// 	if (value != 42 || result != &value)
// 	{
// 		fprintf(stderr, "FAIL\n");
// 		return (1);
// 	}
// 	printf("PASS: value = %d\n", value);
// 	return (0);
// }
