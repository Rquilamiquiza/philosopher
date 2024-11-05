/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rquilami <rquilami@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 14:03:48 by rquilami          #+#    #+#             */
/*   Updated: 2024/11/01 17:25:20 by rquilami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	clean_all(t_program *program)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&program->manager.lock_of_die);
	pthread_mutex_destroy(&program->manager.lock_of_write);
	pthread_mutex_destroy(&program->manager.meal_lock);
	pthread_mutex_destroy(&program->manager.lock_of_meal);
	while (i < program->param.num_philos)
	{
		pthread_mutex_destroy(&program->param.forks[i]);
		i++;
	}
	free(program->param.forks);
	free(program->philos);
	free(program->times_meal);
	free(program);
}

int	main(int argc, char *argv[])
{
	t_program	*program;

	if (verif_arg(argc, argv))
	{
		if (args_values(argc, argv))
		{
			program = malloc(sizeof(t_program));
			program->start_prog = current_time();
			program->philos = malloc(ft_atoi(argv[1]) * sizeof(t_philo));
			init_param(argc, argv, &program->param);
			init_philo(program->philos, program);
			pthread_mutex_init(&program->manager.meal_lock, NULL);
			pthread_mutex_init(&program->manager.lock_of_meal, NULL);
			pthread_mutex_init(&program->manager.lock_of_write, NULL);
			pthread_mutex_init(&program->manager.lock_of_die, NULL);
			create_thread(program);
			clean_all(program);
		}
		else
			printf("invalid argument\n");
	}
	else
		printf("invalid argument\n");
	return (0);
}
