/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rquilami <rquilami@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 13:50:23 by rquilami          #+#    #+#             */
/*   Updated: 2024/11/01 18:03:30 by rquilami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	create_thread(t_program *program)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (program->param.num_philos > 1)
		pthread_create(&program->monitor, NULL, ft_monitor, (void *)program);
	while (i < program->param.num_philos)
	{
		pthread_mutex_lock(&program->manager.meal_lock);
		program->philos[i].last_meal = current_time();
		pthread_mutex_unlock(&program->manager.meal_lock);
		pthread_create(&program->philos[i].thread, NULL, ft_routine,
			&program->philos[i]);
		i++;
		usleep(1000);
	}
	if (program->param.num_philos > 1)
		pthread_join(program->monitor, NULL);
	while (j < program->param.num_philos)
	{
		pthread_join(program->philos[j].thread, NULL);
		j++;
	}
}
