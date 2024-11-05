/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rquilami <rquilami@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 15:11:56 by rquilami          #+#    #+#             */
/*   Updated: 2024/11/01 18:02:55 by rquilami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	write_msg(t_philo *philo, int msg)
{
	pthread_mutex_lock(&philo->program->manager.lock_of_die);
	if (philo->program->sign_died == 0)
	{
		pthread_mutex_unlock(&philo->program->manager.lock_of_die);
		pthread_mutex_lock(&philo->program->manager.lock_of_write);
		if (msg == EAT)
			printf("\033[1;32m[%zu] %d is eating\033[0m\n", current_time()
				- philo->program->start_prog, philo->id);
		else if (msg == FORK)
			printf("\033[38;5;94m[%zu] %d has taken a fork\033[0m\n",
				current_time() - philo->program->start_prog, philo->id);
		else if (msg == SLEEP)
			printf("\033[0;34m[%zu] %d is sleeping\033[0m\n", current_time()
				- philo->program->start_prog, philo->id);
		else if (msg == THINK)
			printf("[%zu] %d is thinking\n", current_time()
				- philo->program->start_prog, philo->id);
		else if (msg == DEAD)
			printf("\033[1;31m[%zu] %d is dead\033[0m\n", current_time()
				- philo->program->start_prog, philo->id);
		pthread_mutex_unlock(&philo->program->manager.lock_of_write);
	}
	else
		pthread_mutex_unlock(&philo->program->manager.lock_of_die);
}

static void	taken_fork(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->r_fork);
		write_msg(philo, FORK);
		pthread_mutex_lock(philo->l_fork);
		write_msg(philo, FORK);
	}
	else
	{
		pthread_mutex_lock(philo->l_fork);
		write_msg(philo, FORK);
		pthread_mutex_lock(philo->r_fork);
		write_msg(philo, FORK);
	}
}

static void	to_eat(t_philo *philo)
{
	taken_fork(philo);
	write_msg(philo, EAT);
	pthread_mutex_lock(&philo->program->manager.meal_lock);
	philo->last_meal = current_time();
	pthread_mutex_unlock(&philo->program->manager.meal_lock);
	philo->num_of_meals++;
	pthread_mutex_lock(&philo->program->manager.lock_of_meal);
	if (philo->program->param.eat_limit
		&& (philo->program->param.eat_limit == philo->num_of_meals))
	{
		philo->program->times_meal[philo->id - 1] = 1;
		pthread_mutex_unlock(&philo->program->manager.lock_of_meal);
	}
	else
		pthread_mutex_unlock(&philo->program->manager.lock_of_meal);
	usleep(philo->program->param.time_to_eat * 1000);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}

static void	only_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->r_fork);
	write_msg(philo, FORK);
	usleep(philo->program->param.time_to_die * 1000);
	pthread_mutex_unlock(philo->r_fork);
	write_msg(philo, DEAD);
	return ;
}

void	*ft_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->program->param.num_philos == 1)
	{
		only_philo(philo);
		return (NULL);
	}
	while (1)
	{
		pthread_mutex_lock(&philo->program->manager.lock_of_die);
		if (philo->program->sign_died)
		{
			pthread_mutex_unlock(&philo->program->manager.lock_of_die);
			return (NULL);
		}
		pthread_mutex_unlock(&philo->program->manager.lock_of_die);
		if (philo->program->times_meal[philo->id - 1])
			break ;
		to_eat(philo);
		write_msg(philo, SLEEP);
		usleep(philo->program->param.time_to_sleep * 1000);
		write_msg(philo, THINK);
	}
	return (NULL);
}
