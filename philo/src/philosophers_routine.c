/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:27 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/12 10:52:40 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*philosophers_routine(void *arguments)
{
	t_philo	*philo;

	philo = (t_philo *)arguments;
	while (philo->p->philosopher_dead == 0)
	{
		if (philosopher_is_dead(philo))
			return (0);
		philosopher_takes_forks(philo);
		if (philosopher_is_dead(philo))
		{
			pthread_mutex_unlock(philo->left_fork);
			pthread_mutex_unlock(philo->right_fork);
			return (0);
		}
		philosopher_is_eating(philo);
		if (philosopher_is_dead(philo))
			return (0);
		philosopher_is_sleeping(philo);
		if (philosopher_is_dead(philo))
			return (0);
		philosopher_is_thinking(philo);
	}
	return (0);
}

void	join_threads(t_general *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_join(data->philosophers[i].thread_id, NULL);
		i++;
	}
}

void	begin_philosophers_routine(t_general *p)
{
	int	i;

	i = 0;
	p->starting_time = get_time();
	while (i < p->number_of_philosophers)
	{
		pthread_create(&p->philosophers[i].thread_id,
			NULL, &philosophers_routine, (void *)&p->philosophers[i]);
		i++;
	}
	i = 0;
	while (i < p->number_of_philosophers)
	{
		pthread_join(p->philosophers[i].thread_id, NULL);
		i++;
	}
}
