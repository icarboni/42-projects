/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 19:59:42 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/07 15:42:37 by icarboni         ###   ########.fr       */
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

typedef struct s_philo
{
	int					id;
	int					time_to_die;
	int					time_to_eat;
	int					time_to_sleep;
	int					last_meal;
	int					is_eating;
	int					number_of_meals;
	pthread_t			thread_id;
	struct s_general	*general;
	pthread_mutex_t		*right_fork;
	pthread_mutex_t		*left_fork;
}	t_philo;

typedef struct s_general
{
	int					number_of_philosophers;
	int					time_to_die;
	int					time_to_sleep;
	int					time_to_eat;
	int					number_of_meals;
	int					starting_time;
	int					philosopher_dead;
	pthread_mutex_t		*fork_mutex;
	pthread_mutex_t		mutex;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	t_philo				*philosophers;
}	t_general;

// philo.c
int		initialise_philosophers(t_general *general);
int		mutex(t_general *general);
void	unlock_philosophers_mutex(t_general *philosophers);
int		create_structs(t_general *general, char **argv);

// arguments_check.c
int		check_arguments(int argc, char **argv);
int		quantity_of_arguments(int argc);
int		arguments_are_int(char **argv);
int		arguments_are_numbers(char **argv);

// philosophers_routine.c
void	*philosophers_routine(void *arguments);
void	join_threads(t_general *data);
void	begin_philosophers_routine(t_general *data);

//philosophers_monitoring.c
int		check_last_meal(t_philo *philo);
int		check_if_one_is_dead(t_general *general);
void	free_philosophers(t_general *philosophers);
void	*begin_monitoring(void *arg);

// philosophers_actions.c
int		philosopher_takes_forks(t_philo *philosophers);
void	philosophers_is_eating(t_philo *philosophers);
void	philosophers_is_sleeping(t_philo *philosophers);
void	philosophers_is_thinking(t_philo *philosophers);
int		philosopher_is_dead(t_philo *philosophers);

// libft_utils.c
int		ft_atoi(const char *str);
long	ft_atoi_long(const char *str);
int		is_numeric(int count);
int		string_is_numeric(char *str);

// utils.c
void	print_message(char *str, t_philo *philosopher);
int		get_time(void);
void	ft_sleep(int time, t_philo *philosophers);
void	print_error(char *str);

#endif