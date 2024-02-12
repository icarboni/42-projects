/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments_check.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:38:57 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/12 15:44:54 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_arguments(int argc, char **argv)
{
	if (quantity_of_arguments(argc) && arguments_are_valid_numbers(argv))
	{
		if (arguments_are_int(argv))
			return (TRUE);
		else
		{
			error("\nArguments should not be above the int limits!");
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

int	arguments_are_int(char **argv)
{
	int	i;

	i = 0;
	while (argv[++i])
		if (ft_atoi_long(argv[i]) > INT_MAX || ft_atoi_long(argv[i]) < INT_MIN)
			return (FALSE);
	return (TRUE);
}

int	arguments_are_valid_numbers(char **argv)
{
	int	i;

	i = 0;
	while (argv[++i])
	{
		if (!string_is_numeric(argv[i]))
			return (FALSE);
		if (i < 6 && ft_atoi(argv[i]) <= 0)
			return (FALSE);
	}
	return (TRUE);
}
