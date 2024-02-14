/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 19:59:51 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 14:35:32 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int create_common(t_common *c, char **argv)
{
	c->num_philo = ft_atoi(argv[1]);
	c->time_to_die = ft_atoi(argv[2]);
	c->time_to_eat = ft_atoi(argv[3]);
	c->time_to_sleep = ft_atoi(argv[4]);
	c->dead = 0;
	if (argv[5])
		c->number_of_meals = ft_atoi(argv[5]);
	else
		c->number_of_meals = -1;
	printf("number of philos: %d\n", c->num_philo);
	printf("time to die: %d\n", c->time_to_die);
	printf("time to eat: %d\n", c->time_to_eat);
	printf("time to sleep: %d\n", c->time_to_sleep);
	printf("number of meals: %d\n", c->number_of_meals);
	printf("dead: %d\n", c->dead);
	if (!mutex(c))
		return (0);
	return (1);
}

int	create_philos(t_philo *philos, t_common *c)
{
	int	i;

	i = 0;
	printf("Creating philos\n");
	while (i < c->num_philo)
	{
		printf("Creating philo %d\n", i);
		philos[i].id = i;
		philos[i].left_fork = &c->fork_mutex[i];
		philos[i].right_fork = &c->fork_mutex[(i + 1) % c->num_philo];
		philos[i].c = c;
		philos[i].last_meal = 0;
		philos[i].is_eating = 0;
		if (c->number_of_meals != -1)
			philos[i].meals_eaten = 0;
		else
			philos[i].meals_eaten = -1;

		printf("\nid: %d\n", philos[i].id);
		printf("left fork: %p\n", philos[i].left_fork);
		printf("right fork: %p\n", philos[i].right_fork);
		printf("last meal: %d\n", philos[i].last_meal);
		printf("is eating: %d\n", philos[i].is_eating);
		printf("number of meals: %d\n", philos[i].meals_eaten);
		printf("<----------------------->\n\n");

		i++;
	}
	return (SUCCESS);
}

int	mutex(t_common *c)
{
	int	i;

	printf("Creating mutex\n");
	i = -1;
	c->fork_mutex = malloc(sizeof(pthread_mutex_t) * c->num_philo);
	if (!c->fork_mutex)
		return (0);
	pthread_mutex_init(&c->dead_mutex, NULL);
	pthread_mutex_init(&c->meal_mutex, NULL);
	pthread_mutex_init(&c->write_mutex, NULL);
	printf("Mutex created\n");
	while (++i < c->num_philo)
		pthread_mutex_init(&c->fork_mutex[i], NULL);
	printf("Forks created\n");
	return (1);
}

int	main(int argc, char **argv)
{
	t_philo		*philos;
	t_common	c;

	if(!check_arguments(argc, argv))
		return (0);
	if(!create_common(&c, argv))
		return (0);
	printf("Allocate philos\n");
	philos = malloc(sizeof(t_philo) * c.num_philo);
	printf("Philos allocated\n");
	if (!philos)
		return (0);
	if(!create_philos(philos, &c))
		return (0);
	begin_philosophers_routine(philos, &c);
	monitor(philos, &c);
	join_threads(philos, &c);
	free(philos);
}
