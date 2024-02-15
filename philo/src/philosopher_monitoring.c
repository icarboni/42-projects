/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_monitoring.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:32 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/15 16:22:40 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_if_one_is_dead(t_philo *philo, t_common *c)
{
	pthread_mutex_lock(&c->meal_mutex);
	if ((get_time() - philo->last_meal >= c->time_to_die)
		&& !philo->is_eating)
		return (pthread_mutex_unlock(&c->meal_mutex), 1);
	pthread_mutex_unlock(&c->meal_mutex);
	return (0);
}

int	check_death(t_philo *philos, t_common *c)
{
	int	i;

	i = 0;
	while (i < c->num_philo)
	{
		if (check_if_one_is_dead(&philos[i], c))
		{
			print_message("died", &philos[i]);
			pthread_mutex_lock(&c->end_mutex);
			c->end = 1;
			pthread_mutex_unlock(&c->end_mutex);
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
		pthread_mutex_lock(&c->meal_mutex);
		if (philos[i].meals_eaten < c->number_of_meals)
			return (pthread_mutex_unlock(&c->meal_mutex), 0);
		pthread_mutex_unlock(&c->meal_mutex);
		i++;
	}
	pthread_mutex_lock(&c->end_mutex);
	c->end = 1;
	pthread_mutex_unlock(&c->end_mutex);
	printf("everyone has eaten %d meals\n", c->number_of_meals);
	return (1);
}

void	monitor(t_philo *philos, t_common *c)
{
	while (1)
	{
		if (check_death(philos, c) || check_everyone_ate(philos, c))
		{
			usleep(50);
			return ;
		}
		usleep(200);
	}
}
