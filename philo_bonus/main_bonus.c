/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo_bonus.h"

void	kill_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		kill(data->philos[i].pid, SIGKILL);
		i++;
	}
}

static int	start_processes(t_data *data)
{
	int	i;

	data->start_time = get_time();
	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].pid = fork();
		if (data->philos[i].pid < 0)
			return (kill_all(data), 0);
		if (data->philos[i].pid == 0)
		{
			philosopher(&data->philos[i]);
			exit(0);
		}
		i++;
	}
	return (1);
}

static void	supervise(t_data *data)
{
	int	i;
	int	status;

	i = 0;
	while (i < data->num_philo)
	{
		waitpid(-1, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
			return (kill_all(data));
		if (WIFSIGNALED(status))
			return (kill_all(data));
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
	if (!init_sems(&data))
		return (1);
	if (!start_processes(&data))
		return (cleanup(&data), 1);
	supervise(&data);
	while (waitpid(-1, NULL, 0) > 0)
		;
	cleanup(&data);
	return (0);
}
