/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_monitoring.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:32 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/12 17:52:16 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_last_meal(t_philo *philo)
{
	if (get_time() - philo->p->starting_time > philo->time_to_die)
	{
		philo->p->is_dead = 1;
		printf("%d %d died\n", get_time()
			- philo->p->starting_time, philo->id);
		return (0);
	}
	else
		return (1);
}

int	check_if_one_is_dead(t_general *p)
{
	int	i;

	i = 0;
	while (i < p->num_philo)
	{
		if (check_last_meal(&p->philosophers[i]) == ERROR)
			return (ERROR);
		i++;
	}
	return (1);
}

void	free_philosophers(t_general *p)
{
	free(p->philosophers);
	free(p->fork_mutex);
}

void	*monitor(void *arg)
{
	t_general	*p;

	printf("------------monitoring\n");
	p = (t_general *) arg;
	while (1)
	{
		pthread_mutex_lock(&p->mutex);
		if (check_if_one_is_dead(p) == ERROR)
		{
			usleep(100);
			return (pthread_mutex_unlock(&p->mutex), NULL);
		}
		pthread_mutex_unlock(&p->mutex);
		usleep(200);
	}
}
