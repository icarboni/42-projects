/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:27 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 13:26:45 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

/* void	*philosophers_routine(void *arguments)
{
	t_philo	*philo;

	philo = (t_philo *)arguments;
	while (!philo->p->_dead)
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
} */

void	join_threads(t_philo *philos, t_common *c)
{
	int	i;

	i = 0;
	while (i < c->num_philo)
	{
		pthread_join(philos[i].thread_id, NULL);
		i++;
	}
}

void	begin_philosophers_routine(t_philo *philos, t_common *c)
{
	int	i;

	printf("Creating threads\n");
	i = 0;
	c->starting_time = get_time();
	while (i < c->num_philo)
	{
		if(pthread_create(&philos[i].thread_id, NULL, &philo_routine, (void *)&philos[i]))
			printf("Error creating thread\n -- miss deleting\n");
		i++;
	}
	i = 0;
}
