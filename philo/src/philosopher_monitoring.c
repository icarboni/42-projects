/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_monitoring.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:32 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/07 16:34:55 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_last_meal(t_philo *philo)
{
	if (get_time() - philo->p->starting_time > philo->time_to_die)
	{
		philo->p->philosopher_dead = 1;
		printf("%d %d died\n", get_time()
			- philo->p->starting_time, philo->id);
		return (0);
	}
	else
		return (1);
}

int	check_if_one_is_dead(t_general*p)
{
	int	i;

	i = 0;
	while (i < p->number_of_philosophers)
	{
		if (check_last_meal(&p->philosophers[i]) == ERROR)
			return (ERROR);
		i++;
	}
	return (1);
}

void	free_philosophers(t_general*philosophers)
{
	free(philosophers->philosophers);
	free(philosophers->fork_mutex);
}

void	*begin_monitoring(void *arg)
{
	t_general	*data;

	data = (t_general *) arg;
	while (1)
	{
		pthread_mutex_lock(&data->mutex);
		if (check_if_one_is_dead(data) == ERROR)
		{
			usleep(100);
			return (pthread_mutex_unlock(&data->mutex), NULL);
		}
		pthread_mutex_unlock(&data->mutex);
		usleep(200);
	}
}
