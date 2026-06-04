/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo_bonus.h"

static void	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal = 0;
		data->philos[i].forks = data->forks;
		data->philos[i].print = data->print;
		data->philos[i].meal = NULL;
		data->philos[i].data = data;
		i++;
	}
}

int	init_sems(t_data *data)
{
	sem_unlink(FORKS_SEM);
	sem_unlink(PRINT_SEM);
	data->forks = sem_open(FORKS_SEM, O_CREAT | O_EXCL, 0644, data->num_philo);
	data->print = sem_open(PRINT_SEM, O_CREAT | O_EXCL, 0644, 1);
	if (data->forks == SEM_FAILED || data->print == SEM_FAILED)
		return (printf("Error: semaphore init failed\n"), 0);
	data->philos = malloc(sizeof(t_philo) * data->num_philo);
	if (!data->philos)
		return (printf("Error: malloc failed\n"), 0);
	init_philos(data);
	return (1);
}

void	cleanup(t_data *data)
{
	sem_close(data->forks);
	sem_close(data->print);
	sem_unlink(FORKS_SEM);
	sem_unlink(PRINT_SEM);
	free(data->philos);
}
