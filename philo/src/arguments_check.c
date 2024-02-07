/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arguments_check.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/10 20:38:57 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/07 15:33:30 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	check_arguments(int argc, char **argv)
{
	if (quantity_of_arguments(argc) && arguments_are_numbers(argv))
	{
		if (arguments_are_int(argv))
			return (TRUE);
		return (print_error("\nNo arguments - should be above the int limits!\n\n"), FALSE);
	}
	return (print_error("\n./philo[philos][death_time][eating_time][sleeping_time]\n\n"), FALSE);
}

int	quantity_of_arguments(int argc)
{
	return !(argc < 5 || argc > 6)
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

int	arguments_are_numbers(char **argv)
{
	int	i;

	i = 0;
	while (argv[++i])
	{
		if (!string_is_numeric(argv[i]))
			return (FALSE);
	}
	return (TRUE);
}
