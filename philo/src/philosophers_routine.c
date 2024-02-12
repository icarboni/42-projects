/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:27 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/07 16:44:23 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*philosophers_routine(void *arguments)
{
	t_philo	*philosopher;

	philosopher = (t_philo *)arguments;
	while (philosopher->p->philosopher_dead == 0)
	{
		if (philosopher_is_dead(philosopher))
			return (0);
		philosopher_takes_forks(philosopher);
		if (philosopher_is_dead(philosopher))
		{
			pthread_mutex_unlock(philosopher->left_fork);
			pthread_mutex_unlock(philosopher->right_fork);
			return (0);
		}
		philosophers_is_eating(philosopher);
		if (philosopher_is_dead(philosopher))
			return (0);
		philosophers_is_sleeping(philosopher);
		if (philosopher_is_dead(philosopher))
			return (0);
		philosophers_is_thinking(philosopher);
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
