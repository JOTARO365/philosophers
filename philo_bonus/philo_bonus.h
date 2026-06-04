/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <semaphore.h>
# include <fcntl.h>
# include <signal.h>
# include <limits.h>

# define FORKS_SEM "/philo_forks"
# define PRINT_SEM "/philo_print"

typedef struct s_data	t_data;

typedef struct s_philo
{
	int			id;
	pid_t		pid;
	long		meals_eaten;
	long		last_meal;
	pthread_t	monitor;
	sem_t		*forks;
	sem_t		*print;
	sem_t		*meal;
	t_data		*data;
}	t_philo;

typedef struct s_data
{
	int		num_philo;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	long	must_eat;
	long	start_time;
	sem_t	*forks;
	sem_t	*print;
	t_philo	*philos;
}	t_data;

/* parse_bonus.c */
int		parse_args(t_data *data, int argc, char **argv);

/* init_bonus.c */
int		init_sems(t_data *data);
void	cleanup(t_data *data);

/* utils_bonus.c */
long	get_time(void);
void	precise_sleep(long ms);
void	put_msg(t_data *data, int id, char *msg);
void	print_status(t_philo *philo, char *msg);

/* philo_bonus.c */
void	philosopher(t_philo *philo);

/* main_bonus.c */
void	kill_all(t_data *data);

#endif
