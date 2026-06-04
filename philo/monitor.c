/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_stopped(t_data *data)
{
	int	stopped;

	pthread_mutex_lock(&data->stop_lock);
	stopped = data->stop;
	pthread_mutex_unlock(&data->stop_lock);
	return (stopped);
}

void	set_stop(t_data *data)
{
	pthread_mutex_lock(&data->stop_lock);
	data->stop = 1;
	pthread_mutex_unlock(&data->stop_lock);
}

static int	someone_died(t_philo *philo)
{
	long	since;

	pthread_mutex_lock(&philo->meal_lock);
	since = get_time() - philo->last_meal;
	pthread_mutex_unlock(&philo->meal_lock);
	if (since > philo->data->time_to_die)
	{
		pthread_mutex_lock(&philo->data->print_lock);
		set_stop(philo->data);
		put_msg(philo->data, philo->id, "died");
		pthread_mutex_unlock(&philo->data->print_lock);
		return (1);
	}
	return (0);
}

static int	all_ate(t_data *data)
{
	int	i;
	int	full;

	if (data->must_eat < 0)
		return (0);
	i = 0;
	full = 0;
	while (i < data->num_philo)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		if (data->philos[i].meals_eaten >= data->must_eat)
			full++;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		i++;
	}
	if (full == data->num_philo)
		return (set_stop(data), 1);
	return (0);
}

void	monitor(t_data *data)
{
	int	i;

	while (!is_stopped(data))
	{
		i = 0;
		while (i < data->num_philo)
		{
			if (someone_died(&data->philos[i]))
				return ;
			i++;
		}
		if (all_ate(data))
			return ;
		usleep(500);
	}
}
