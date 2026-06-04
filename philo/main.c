/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	start_threads(t_data *data)
{
	int	i;

	data->start_time = get_time();
	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].last_meal = data->start_time;
		if (pthread_create(&data->philos[i].thread, NULL, routine,
				&data->philos[i]) != 0)
			return (set_stop(data), 0);
		i++;
	}
	return (1);
}

static void	join_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 5 && argc != 6)
		return (printf("Usage: %s n_philo t_die t_eat t_sleep "
				"[n_meals]\n", argv[0]), 1);
	if (!parse_args(&data, argc, argv))
		return (1);
	if (data.must_eat == 0)
		return (0);
	if (!init_data(&data))
		return (printf("Error: initialization failed\n"), 1);
	if (start_threads(&data))
		monitor(&data);
	join_threads(&data);
	cleanup(&data);
	return (0);
}
