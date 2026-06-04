/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wiaon-in <wiaon-in@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 00:00:00 by wiaon-in          #+#    #+#             */
/*   Updated: 2026/05/21 00:00:00 by wiaon-in         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

void	precise_sleep(long ms, t_data *data)
{
	long	start;

	start = get_time();
	while (get_time() - start < ms)
	{
		if (is_stopped(data))
			break ;
		usleep(200);
	}
}

static int	ft_ltoa(long n, char *buf)
{
	char	tmp[24];
	int		len;
	int		i;

	len = 0;
	if (n == 0)
		tmp[len++] = '0';
	while (n > 0)
	{
		tmp[len++] = '0' + (n % 10);
		n /= 10;
	}
	i = 0;
	while (len > 0)
		buf[i++] = tmp[--len];
	return (i);
}

void	put_msg(t_data *data, int id, char *msg)
{
	char	buf[64];
	int		i;
	int		j;

	i = ft_ltoa(get_time() - data->start_time, buf);
	buf[i++] = ' ';
	i += ft_ltoa(id, buf + i);
	buf[i++] = ' ';
	j = 0;
	while (msg[j])
		buf[i++] = msg[j++];
	buf[i++] = '\n';
	write(1, buf, i);
}

void	print_status(t_philo *philo, char *msg)
{
	pthread_mutex_lock(&philo->data->print_lock);
	if (!is_stopped(philo->data))
		put_msg(philo->data, philo->id, msg);
	pthread_mutex_unlock(&philo->data->print_lock);
}
