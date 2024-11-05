/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rquilami <rquilami@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 12:38:54 by rquilami          #+#    #+#             */
/*   Updated: 2024/11/01 17:27:04 by rquilami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define EAT 1
# define DEAD 2
# define SLEEP 3
# define THINK 4
# define FORK 5

typedef struct s_program	t_program;

typedef struct s_manager
{
	pthread_mutex_t			lock_of_die;
	pthread_mutex_t			meal_lock;
	pthread_mutex_t			lock_of_write;
	pthread_mutex_t			lock_of_meal;
}							t_manager;

typedef struct s_parameters
{
	int						num_philos;
	int						eat_limit;
	pthread_mutex_t			*forks;
	size_t					time_to_die;
	size_t					time_to_eat;
	size_t					time_to_sleep;
}							t_parameters;

typedef struct s_philo
{
	int						id;
	int						num_of_meals;
	int						eating;
	pthread_t				thread;
	size_t					last_meal;
	size_t					time_of_begin;
	pthread_t				tid;
	pthread_mutex_t			*r_fork;
	pthread_mutex_t			*l_fork;
	t_program				*program;
}							t_philo;

typedef struct s_program
{
	int						sign_died;
	int						*times_meal;
	size_t					start_prog;
	pthread_t				monitor;
	t_philo					*philos;
	t_parameters			param;
	t_manager				manager;
}							t_program;

void						init_param(int ac, char *av[], t_parameters *param);
void						write_msg(t_philo *philo, int msg);
void						init_philo(t_philo *philos, t_program *program);
void						create_thread(t_program *program);
int							ft_atoi(const char *str);
int							ft_isdigit(int c);
int							verif_arg(int argc, char *argv[]);
int							check_dead(t_philo *philo);
int							args_values(int argc, char *argv[]);
void						*ft_routine(void *arg);
void						*ft_monitor(void *arg);
size_t						current_time(void);

#endif