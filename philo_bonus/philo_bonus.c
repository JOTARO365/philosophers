/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo_bonus.h"

static void	open_meal_sem(t_philo *philo)
{
	char	name[8];
	int		i;

	i = 0;
	name[i++] = '/';
	name[i++] = 'm';
	if (philo->id >= 100)
		name[i++] = '0' + (philo->id / 100) % 10;
	if (philo->id >= 10)
		name[i++] = '0' + (philo->id / 10) % 10;
	name[i++] = '0' + philo->id % 10;
	name[i] = '\0';
	sem_unlink(name);
	philo->meal = sem_open(name, O_CREAT | O_EXCL, 0644, 1);
	sem_unlink(name);
}

static void	*death_monitor(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		sem_wait(philo->meal);
		if (get_time() - philo->last_meal > philo->data->time_to_die)
		{
			sem_wait(philo->print);
			put_msg(philo->data, philo->id, "died");
			exit(1);
		}
		if (philo->data->must_eat > 0
			&& philo->meals_eaten >= philo->data->must_eat)
			return (sem_post(philo->meal), (void *)0);
		sem_post(philo->meal);
		usleep(500);
	}
	return (NULL);
}

static void	eat(t_philo *philo)
{
	sem_wait(philo->forks);
	print_status(philo, "has taken a fork");
	sem_wait(philo->forks);
	print_status(philo, "has taken a fork");
	sem_wait(philo->meal);
	philo->last_meal = get_time();
	philo->meals_eaten++;
	sem_post(philo->meal);
	print_status(philo, "is eating");
	precise_sleep(philo->data->time_to_eat);
	sem_post(philo->forks);
	sem_post(philo->forks);
}

void	philosopher(t_philo *philo)
{
	open_meal_sem(philo);
	philo->last_meal = get_time();
	if (pthread_create(&philo->monitor, NULL, death_monitor, philo) != 0)
		exit(1);
	if (philo->id % 2 == 0)
		precise_sleep(philo->data->time_to_eat / 2);
	while (1)
	{
		eat(philo);
		print_status(philo, "is sleeping");
		precise_sleep(philo->data->time_to_sleep);
		print_status(philo, "is thinking");
		if (philo->data->must_eat > 0
			&& philo->meals_eaten >= philo->data->must_eat)
			break ;
	}
	pthread_join(philo->monitor, NULL);
	exit(0);
}
