/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 19:59:51 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/07 16:24:06 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	init_philosophers(t_general*p)
{
	int	i;

	i = 0;
	p->philosophers = malloc(sizeof(t_philo)
			* p->number_of_philosophers);
	if (!p->philosophers)
		return (FAILURE);
	while (i < p->number_of_philosophers)
	{
		p->philosophers[i].id = i + 1;
		p->philosophers[i].left_fork = &p->fork_mutex[i];
		p->philosophers[i].right_fork = &p->fork_mutex[(i + 1)
			% p->number_of_philosophers];
		p->philosophers[i].p = p;
		p->philosophers[i].time_to_die = p->time_to_die;
		p->philosophers[i].time_to_eat = p->time_to_eat;
		p->philosophers[i].time_to_sleep = p->time_to_sleep;
		p->philosophers[i].last_meal = 0;
		p->philosophers[i].is_eating = 0;
		p->philosophers[i].number_of_meals = 0;
		i++;
	}
	return (SUCCESS);
}

int	mutex(t_general*p)
{
	int	i;

	i = 0;
	p->fork_mutex
		= malloc(sizeof(pthread_mutex_t) * p->number_of_philosophers);
	if (!p->fork_mutex)
		return (FAILURE);
	while (i++ < p->number_of_philosophers)
		pthread_mutex_init(&p->fork_mutex[i], NULL);
	pthread_mutex_init(&p->mutex, NULL);
	return (SUCCESS);
}

void	unlock_philosophers_mutex(t_general*philosophers)
{
	pthread_mutex_unlock(philosophers->left_fork);
	pthread_mutex_unlock(philosophers->right_fork);
}

int	create_structs(t_general*p, char **argv)
{
	p->number_of_philosophers = ft_atoi(argv[1]);
	p->time_to_die = ft_atoi(argv[2]);
	p->time_to_eat = ft_atoi(argv[3]);
	p->time_to_sleep = ft_atoi(argv[4]);
	if (argv[5])
		p->number_of_meals = ft_atoi(argv[5]);
	else
		p->number_of_meals = -1;
	p->philosopher_dead = 0;
	if (mutex(p) == FAILURE)
		return (FAILURE);
	if (init_philosophers(p) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

int	main(int argc, char **argv)
{
	t_general	p;

	if (check_arguments(argc, argv))
	{
		if (create_structs(&p, argv))
		{
			begin_philosophers_routine(&p);
			begin_monitoring(&p);
			join_threads(&p);
			free_philosophers(&p);
		}
	}
}
