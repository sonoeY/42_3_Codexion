/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ___test_print.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: soyamagu <soyamagu@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:04:52 by soyamagu          #+#    #+#             */
/*   Updated: 2026/10/12 11:17:07 by soyamagu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// [main: print_datasets]

// void	print_dataset(t_args_value *args)
// {
// 	int 			i = NUM_CODERS;
// 	int				n = 0;

// 	while (i <= DOGLE_COOLDOWN)
// 	{
// 		if (i == NUM_CODERS)
// 			n = args->number_of_coders;
// 		if (i == TIME_BURNOUT)
// 			n = args->time_to_burnout;
// 		if (i == TIME_COMPILE)
// 			n = args->time_to_compile;
// 		if (i == TIME_DEBUG)
// 			n = args->time_to_debug;
// 		if (i == TIME_REFACTOR)
// 			n = args->time_to_refactor;
// 		if (i == REQUIRED_COMPILES)
// 			n = args->number_of_compiles_required;
// 		if (i == DOGLE_COOLDOWN)
// 			n = args->dongle_cooldown;
// 		printf("[%d]: %d\n", i, n);
// 		i++;
// 	}
// 	if (i == SCHEDULER)
// 		printf ("[%d]: %s\n", i, args->scheduler);
// 	return ;
// }


// [main: func for checking whether coder inputs have done in safe]

// int				i = 0;

// while (i < args.number_of_coders)
// {
// 	printf("[%d] %d\n", i, coders[i].id);
// 	printf("ok\n");
// 	i++;
// }
