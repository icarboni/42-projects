#include "../includes/philosophers.h"

void	*philo_routine(void *pointer)
{
	t_philo	*philo;

	philo = (t_philo *)pointer;
	if (philo->id % 2 == 0)
		ft_sleep(1, philo);
	while (!philosopher_is_dead(philo))
	{
		eat(philo);
		philosopher_is_sleeping(philo);
		philosopher_is_thinking(philo);
	}
	return (pointer);
}

void	eat(t_philo *philo)
{
	pthread_mutex_lock(philo->right_fork);
	print_message("has taken a fork", philo);
	printf("fork: %d, code: %p\n", philo->id + 2 % philo->c->num_philo, philo->right_fork);
	if (philo->c->num_philo == 0)
	{
		ft_sleep(philo->c->time_to_die, philo);
		pthread_mutex_unlock(philo->right_fork);
		return ;
	}
	pthread_mutex_lock(philo->left_fork);
	print_message("has taken a fork", philo);
	printf("fork: %d, code: %p\n", philo->id + 1, philo->left_fork);
	print_message("is eating", philo);
	pthread_mutex_lock(&philo->c->meal_mutex);
	philo->is_eating = 1;
	printf("-----last meal: %d\n", get_time() - philo->last_meal);
	philo->last_meal = get_time();
	printf("---last meal: %d\n", get_time() - philo->last_meal);
	if (philo->meals_eaten != -1)
		philo->meals_eaten++;
	pthread_mutex_unlock(&philo->c->meal_mutex);
	ft_sleep(philo->c->time_to_eat, philo);
	philo->is_eating = 0;
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}