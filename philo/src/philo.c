/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 19:59:51 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/12 17:51:06 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	create_philosophers(t_general*p)
{
	int	i;

	i = 0;
	p->philosophers = malloc(sizeof(t_philo)
			* p->num_philo);
	if (!p->philosophers)
		return (FAILURE);
	while (i < p->num_philo)
	{
		p->philosophers[i].id = i + 1;
		p->philosophers[i].left_fork = &p->fork_mutex[i];
		p->philosophers[i].right_fork = &p->fork_mutex[(i + 1) % p->num_philo];
		p->philosophers[i].p = p;
		p->philosophers[i].time_to_die = p->time_to_die;
		p->philosophers[i].time_to_eat = p->time_to_eat;
		p->philosophers[i].time_to_sleep = p->time_to_sleep;
		p->philosophers[i].last_meal = 0;
		p->philosophers[i].is_eating = 0;
		if (p->number_of_meals != -1)
			p->philosophers[i].meals_eaten = 0;
		else
			p->philosophers[i].meals_eaten = -1;

		printf("\nid: %d\n", p->philosophers[i].id);
		printf("left fork: %p\n", p->philosophers[i].left_fork);
		printf("right fork: %p\n", p->philosophers[i].right_fork);
		printf("time to die: %d\n", p->philosophers[i].time_to_die);
		printf("time to eat: %d\n", p->philosophers[i].time_to_eat);
		printf("time to sleep: %d\n", p->philosophers[i].time_to_sleep);
		printf("last meal: %d\n", p->philosophers[i].last_meal);
		printf("is eating: %d\n", p->philosophers[i].is_eating);
		printf("number of meals: %d\n", p->philosophers[i].meals_eaten);
		printf("<----------------------->\n\n");

		i++;
	}
	return (SUCCESS);
}

int	mutex(t_general *p)
{
	int	i;

	i = 0;
	p->fork_mutex = malloc(sizeof(pthread_mutex_t) * p->num_philo);
	if (!p->fork_mutex)
		return (FAILURE);
	pthread_mutex_init(&p->mutex, NULL);
	while (i++ < p->num_philo)
		pthread_mutex_init(&p->fork_mutex[i], NULL);
	return (SUCCESS);
}

void	unlock_philosophers_mutex(t_general*philosophers)
{
	pthread_mutex_unlock(philosophers->left_fork);
	pthread_mutex_unlock(philosophers->right_fork);
}

int	create_structs(t_general*p, char **argv)
{
	p->num_philo = ft_atoi(argv[1]);
	p->time_to_die = ft_atoi(argv[2]);
	p->time_to_eat = ft_atoi(argv[3]);
	p->time_to_sleep = ft_atoi(argv[4]);
	p->is_dead = 0;
	if (argv[5])
		p->number_of_meals = ft_atoi(argv[5]);
	else
		p->number_of_meals = -1;

	printf("\nnumber of philo: %d\n", p->num_philo);
	printf("time to die: %d\n", p->time_to_die);
	printf("time to eat: %d\n", p->time_to_eat);
	printf("time to sleep: %d\n", p->time_to_sleep);
	printf("number of meals: %d\n", p->number_of_meals);
	printf("starting time: %d\n", p->starting_time);
	printf("philosopher dead: %d\n\n", p->is_dead);
	printf("<----------------------->\n\n");

	if (mutex(p) == FAILURE)
		return (FAILURE);
	if (create_philosophers(p) == FAILURE)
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
			monitor(&p);
			join_threads(&p);
			free_philosophers(&p);
		}
	}
}
