/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments_check.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:38:57 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/14 13:46:26 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_arguments(int argc, char **argv)
{
	if (quantity_of_arguments(argc) && arguments_are_numbers(argc, argv))
	{
		if (arguments_are_valid(argc, argv))
			return (TRUE);
		else
		{
			error("\nArgs should be > 0 and above the int limits!");
			return (FALSE);
		}
	}
	error("\n./philo[philos][death_time][eating_time][sleeping_time]\n\n");
	return (FALSE);
}

int	quantity_of_arguments(int argc)
{
	return (!(argc < 5 || argc > 6));
}

int	arguments_are_valid(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (ft_atoi_long(argv[i]) > INT_MAX || ft_atoi_long(argv[i]) < INT_MIN)
			return (FALSE);
		if (ft_atoi(argv[i]) <= 0)
			return (FALSE);
		i++;
	}
	return (TRUE);
}

int	arguments_are_numbers(int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{

		if (!string_is_numeric(argv[i]))
			return (FALSE);
		i++;
	}
	return (TRUE);
}
