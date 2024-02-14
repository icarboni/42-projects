/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 19:59:42 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 13:39:43 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H

# define PHILOSOPHERS_H

# define TRUE 		1
# define FALSE		0
# define SUCCESS	1
# define ERROR		0
# define FAILURE	0

# include <stdio.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_common
{
	int					num_philo;
	int					time_to_die;
	int					time_to_sleep;
	int					time_to_eat;
	int					number_of_meals;
	int					starting_time;
	int					dead;
	pthread_mutex_t*	fork_mutex;
	pthread_mutex_t		dead_mutex;
	pthread_mutex_t		meal_mutex;
	pthread_mutex_t		write_mutex;
}	t_common;

typedef struct s_philo
{
	int					id;
	int					last_meal;
	int					is_eating;
	int					meals_eaten;
	pthread_t			thread_id;
	pthread_mutex_t		*right_fork;
	pthread_mutex_t		*left_fork;
	struct s_common		*c;
}	t_philo;

// philo.c
int		create_common(t_common *c, char **argv);
int		create_philos(t_philo *philos, t_common *c);
int		mutex(t_common *c);

// arguments_check.c
int		check_arguments(int argc, char **argv);
int		quantity_of_arguments(int argc);
int		arguments_are_valid(int argc, char **argv);
int		arguments_are_numbers(int argc, char **argv);

// philosophers_routine.c
//void	*philosophers_routine(void *arguments);
void	join_threads(t_philo *philos, t_common *c);
void	begin_philosophers_routine(t_philo *philos, t_common *c);

//philosophers_monitoring.c
//int		check_last_meal(t_philo *philo);
int	check_if_one_is_dead(t_philo *philo, t_common *c);
//void	free_philosophers(t_general *p);
void	*monitor(t_philo *philos, t_common *c);

// philosophers_actions.c
//int		philosopher_takes_forks(t_philo *philo);
//void	philosopher_is_eating(t_philo *philo);
void	philosopher_is_sleeping(t_philo *philo);
void	philosopher_is_thinking(t_philo *philo);
int		philosopher_is_dead(t_philo *philo);

// libft_utils.c
int		ft_atoi(const char *str);
long	ft_atoi_long(const char *str);
int		is_numeric(int count);
int		string_is_numeric(char *str);

// utils.c
void	print_message(char *str, t_philo *philo);
int		get_time(void);
void	ft_sleep(int time, t_philo *philo);
void	error(char *str);

// new_philos.c
void	*philo_routine(void *pointer);
void	eat(t_philo *philo);

#endif