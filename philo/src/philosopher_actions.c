/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_actions.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:52 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/07 16:48:50 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	philosopher_takes_forks(t_philo *philosopher)
{
	if (philosopher->id % 2 == 0)
		pthread_mutex_lock(philosopher->right_fork);
	else
		pthread_mutex_lock(philosopher->left_fork);
	if (!philosopher_is_dead(philosopher))
		print_message("has taken a fork", philosopher);
	if (philosopher->id % 2 == 0)
	{
		if (pthread_mutex_lock(philosopher->left_fork) != 0)
			return (pthread_mutex_unlock(philosopher->right_fork), 1);
		if (!philosopher_is_dead(philosopher))
			print_message("has taken a fork", philosopher);
	}
	else
	{
		if (pthread_mutex_lock(philosopher->right_fork) != 0)
			return (pthread_mutex_unlock(philosopher->left_fork), 1);
		if (!philosopher_is_dead(philosopher))
			print_message("has taken a fork", philosopher);
	}
	return (0);
}

void	philosophers_is_eating(t_philo *philosophers)
{
	print_message("is eating", philosophers);
	pthread_mutex_lock(&philosophers->p->mutex);
	philosophers->last_meal = get_time() - philosophers->p->starting_time;
	philosophers->time_to_die = philosophers->last_meal
		+ philosophers->p->time_to_die;
	pthread_mutex_unlock(&philosophers->p->mutex);
	ft_sleep(philosophers->p->time_to_eat, philosophers);
	pthread_mutex_lock(&philosophers->p->mutex);
	if (philosophers->number_of_meals != -1)
		philosophers->number_of_meals++;
	pthread_mutex_unlock(&philosophers->p->mutex);
	pthread_mutex_unlock(philosophers->left_fork);
	pthread_mutex_unlock(philosophers->right_fork);
}

void	philosophers_is_sleeping(t_philo *philosophers)
{
	print_message("is sleeping", philosophers);
	ft_sleep(philosophers->p->time_to_sleep, philosophers);
}

void	philosophers_is_thinking(t_philo *philosophers)
{
	print_message("is thinking", philosophers);
}

int	philosopher_is_dead(t_philo *philosophers)
{
	pthread_mutex_lock(&philosophers->p->mutex);
	if (philosophers->p->philosopher_dead == 1)
	{
		pthread_mutex_unlock(&philosophers->p->mutex);
		return (1);
	}
	pthread_mutex_unlock(&philosophers->p->mutex);
	return (0);
}
