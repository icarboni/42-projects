/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_routine.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:39:27 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/15 14:06:02 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*philo_routine(void *pointer)
{
	t_philo	*philo;

	philo = (t_philo *)pointer;
	if (philo->c->num_philo == 1)
			lonely_philo(philo);
	if (philo->id % 2 == 0)
		ft_sleep(1, philo);
	while (!is_end_condition(philo))
	{
		philosopher_is_eating(philo);
		philosopher_is_sleeping(philo);
		philosopher_is_thinking(philo);
	}
	return (pointer);
}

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

void	begin_routine(t_philo *philos, t_common *c)
{
	int	i;

	i = 0;
	c->starting_time = get_time();
	while (i < c->num_philo)
	{
		if (pthread_create(&philos[i].thread_id, NULL,
				&philo_routine, (void *)&philos[i]))
			printf("Error creating thread\n");
		i++;
	}
}
