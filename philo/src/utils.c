/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:41 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 14:07:58 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	print_message(char *str, t_philo *philo)
{
	if (!philosopher_is_dead(philo))
	{
		pthread_mutex_lock(&philo->c->write_mutex);
		printf("%d %d %s\n", get_time() - philo->c->starting_time, philo->id + 1, str);
		pthread_mutex_unlock(&philo->c->write_mutex);
	}
}

int	get_time(void)
{
	static struct timeval	t;

	gettimeofday(&t, NULL);
	return ((t.tv_sec * 1000) + (t.tv_usec / 1000));
}

void	ft_sleep(int time, t_philo *philo)
{
	int	start;

	start = get_time();
	while ((get_time() - start) < time && !philosopher_is_dead(philo))
		usleep(50);
}

void	error(char *str)
{
	printf("%s\n", str);
	exit(1);
}
