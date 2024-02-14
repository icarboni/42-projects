/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_monitoring.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:32 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 17:59:08 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_if_one_is_dead(t_philo *philos, t_common *c)
{
	int	i;
	int	death_time;

	i = 0;
	while (i < c->num_philo)
	{
		if ((get_time() - philos[i].last_meal >= c->time_to_die)
			&& !philos[i].is_eating)
		{
			c->dead = 1;
			death_time = get_time() - c->starting_time;
			printf("%d %d died\n", death_time, philos[i].id + 1);
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_everyone_ate(t_philo *philos, t_common *c)
{
	int	i;

	i = 0;
	if (c->number_of_meals == -1)
		return (0);
	while (i < c->num_philo)
	{
		if (philos[i].meals_eaten != c->number_of_meals)
			return (0);
		i++;
	}
	c->full = 1;
	printf("everyone has eaten %d meals\n", c->number_of_meals);
	return (1);
}

void	*monitor(t_philo *philos, t_common *c)
{
	while (1)
	{
		pthread_mutex_lock(&c->dead_mutex);
		pthread_mutex_lock(&c->write_mutex);
		pthread_mutex_lock(&c->meal_mutex);
		if (check_everyone_ate(philos, c) || check_if_one_is_dead(philos, c))
		{
			usleep(50);
			pthread_mutex_unlock(&c->write_mutex);
			pthread_mutex_unlock(&c->meal_mutex);
			return (pthread_mutex_unlock(&c->dead_mutex), NULL);
		}
		pthread_mutex_unlock(&c->meal_mutex);
		pthread_mutex_unlock(&c->write_mutex);
		pthread_mutex_unlock(&c->dead_mutex);
		usleep(200);
	}
}
