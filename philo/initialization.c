/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rquilami <rquilami@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 12:44:28 by rquilami          #+#    #+#             */
/*   Updated: 2024/11/01 18:27:17 by rquilami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_param(int ac, char *av[], t_parameters *param)
{
	param->num_philos = ft_atoi(av[1]);
	param->time_to_die = ft_atoi(av[2]);
	param->time_to_eat = ft_atoi(av[3]);
	param->time_to_sleep = ft_atoi(av[4]);
	if (ac == 6)
		param->eat_limit = ft_atoi(av[5]);
	else
		param->eat_limit = 0;
}

void	init_philo(t_philo *philos, t_program *program)
{
	int	i;
	int	j;

	i = 0;
	j = -1;
	program->sign_died = 0;
	program->param.forks = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t)
			* program->param.num_philos);
	program->times_meal = (int *)malloc(sizeof(int)
			* program->param.num_philos);
	while (++j < program->param.num_philos)
		pthread_mutex_init(&program->param.forks[j], NULL);
	while (i < program->param.num_philos)
	{
		philos[i].id = i + 1;
		philos[i].l_fork = &program->param.forks[i];
		philos[i].r_fork = &program->param.forks[(i + 1)
			% program->param.num_philos];
		philos[i].num_of_meals = 0;
		philos[i].program = program;
		philos[i].eating = 0;
		philos[i].last_meal = 0;
		program->times_meal[i] = 0;
		i++;
	}
}
