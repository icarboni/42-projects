/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_monitoring.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:32 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 15:12:41 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

/* int	check_last_meal(t_philo *philo, t_common *c)
{
	if (get_time() - c->starting_time > c->time_to_die)
	{
		c->dead = 1;
		printf("%d %d died\n", get_time() - c->starting_time, philo->id);
		return (0);
	}
	else
		return (1);
} */

int	check_if_one_is_dead(t_philo *philos, t_common *c)
{
	int	i;

	i = 0;
	while (i < c->num_philo)
	{
		if (get_time() - philos[i].last_meal >= c->time_to_die && !philos[i].is_eating)
		{
			c->dead = 1;
			printf("%d %d died\n", get_time() - c->starting_time, philos[i].id);
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitor(t_philo *philos, t_common *c)
{
	printf("------------monitoring\n");
	while (1)
	{
		pthread_mutex_lock(&c->dead_mutex);
		if (check_if_one_is_dead(philos, c))
		{
			usleep(50);
			return (pthread_mutex_unlock(&c->dead_mutex), NULL);
		}
		pthread_mutex_unlock(&c->dead_mutex);
		usleep(200);
	} 
}
