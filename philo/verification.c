/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verification.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rquilami <rquilami@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 08:58:36 by rquilami          #+#    #+#             */
/*   Updated: 2024/11/01 17:57:33 by rquilami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_eat(t_program *program)
{
	int	i;

	i = 0;
	while (i < program->param.num_philos)
	{
		pthread_mutex_lock(&program->manager.lock_of_meal);
		if (program->times_meal[i] == 0)
			return (pthread_mutex_unlock(&program->manager.lock_of_meal), 0);
		pthread_mutex_unlock(&program->manager.lock_of_meal);
		i++;
	}
	pthread_mutex_lock(&program->manager.lock_of_die);
	program->sign_died = 1;
	pthread_mutex_unlock(&program->manager.lock_of_die);
	return (1);
}

static int	control_die(t_program *program)
{
	int	i;

	i = 0;
	while (i < program->param.num_philos)
	{
		usleep(1000);
		pthread_mutex_lock(&program->manager.meal_lock);
		if ((current_time()
				- program->philos[i].last_meal) > program->param.time_to_die)
		{
			pthread_mutex_unlock(&program->manager.meal_lock);
			write_msg(&program->philos[i], DEAD);
			pthread_mutex_lock(&program->manager.lock_of_die);
			program->sign_died = 1;
			pthread_mutex_unlock(&program->manager.lock_of_die);
			return (1);
		}
		pthread_mutex_unlock(&program->manager.meal_lock);
		i++;
	}
	if (all_eat(program))
		return (1);
	return (0);
}

void	*ft_monitor(void *arg)
{
	t_program	*program;

	program = (t_program *)arg;
	while (1)
	{
		if (control_die(program))
			break ;
	}
	return (NULL);
}
