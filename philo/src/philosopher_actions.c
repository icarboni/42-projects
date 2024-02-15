/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher_actions.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:52 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/15 14:08:18 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	philosopher_is_eating(t_philo *philo)
{
	pthread_mutex_lock(philo->right_fork);
	print_message("has taken a fork", philo);
	pthread_mutex_lock(philo->left_fork);
	print_message("has taken a fork", philo);
	print_message("is eating", philo);
	pthread_mutex_lock(&philo->c->meal_mutex);
	philo->is_eating = 1;
	philo->last_meal = get_time();
	if (philo->meals_eaten != -1)
		philo->meals_eaten++;
	pthread_mutex_unlock(&philo->c->meal_mutex);
	ft_sleep(philo->c->time_to_eat, philo);
	philo->is_eating = 0;
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	lonely_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->right_fork);
	print_message("has taken a fork", philo);
	ft_sleep(philo->c->time_to_die, philo);
	pthread_mutex_lock(&philo->c->meal_mutex);
	philo->last_meal = philo->c->starting_time;
	pthread_mutex_unlock(&philo->c->meal_mutex);
	pthread_mutex_unlock(philo->right_fork);
	return ;
}

void	philosopher_is_sleeping(t_philo *philo)
{
	print_message("is sleeping", philo);
	ft_sleep(philo->c->time_to_sleep, philo);
}

void	philosopher_is_thinking(t_philo *philo)
{
	print_message("is thinking", philo);
}

int	is_end_condition(t_philo *philo)
{
	pthread_mutex_lock(&philo->c->end_mutex);
	if (philo->c->end)
		return (pthread_mutex_unlock(&philo->c->end_mutex), 1);
	pthread_mutex_unlock(&philo->c->end_mutex);
	return (0);
}
