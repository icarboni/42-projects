/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_actions.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:52 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/12 10:53:23 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	philosopher_takes_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
		pthread_mutex_lock(philo->right_fork);
	else
		pthread_mutex_lock(philo->left_fork);
	if (!philosopher_is_dead(philo))
		print_message("has taken a fork", philo);
	if (philo->id % 2 == 0)
	{
		if (pthread_mutex_lock(philo->left_fork) != 0)
			return (pthread_mutex_unlock(philo->right_fork), 1);
		if (!philosopher_is_dead(philo))
			print_message("has taken a fork", philo);
	}
	else
	{
		if (pthread_mutex_lock(philo->right_fork) != 0)
			return (pthread_mutex_unlock(philo->left_fork), 1);
		if (!philosopher_is_dead(philo))
			print_message("has taken a fork", philo);
	}
	return (0);
}

void	philosopher_is_eating(t_philo *philo)
{
	print_message("is eating", philo);
	pthread_mutex_lock(&philo->p->mutex);
	philo->last_meal = get_time() - philo->p->starting_time;
	philo->time_to_die = philo->last_meal
		+ philo->p->time_to_die;
	pthread_mutex_unlock(&philo->p->mutex);
	ft_sleep(philo->p->time_to_eat, philo);
	pthread_mutex_lock(&philo->p->mutex);
	if (philo->number_of_meals != -1)
		philo->number_of_meals++;
	pthread_mutex_unlock(&philo->p->mutex);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	philosopher_is_sleeping(t_philo *philo)
{
	print_message("is sleeping", philo);
	ft_sleep(philo->p->time_to_sleep, philo);
}

void	philosopher_is_thinking(t_philo *philo)
{
	print_message("is thinking", philo);
}

int	philosopher_is_dead(t_philo *philo)
{
	pthread_mutex_lock(&philo->p->mutex);
	if (philo->p->philosopher_dead == 1)
	{
		pthread_mutex_unlock(&philo->p->mutex);
		return (1);
	}
	pthread_mutex_unlock(&philo->p->mutex);
	return (0);
}
