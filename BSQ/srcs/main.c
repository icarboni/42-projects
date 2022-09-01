/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/01 10:54:41 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 14:21:06 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/lib.h"

void	ft_more_arguments(t_map *map, int f, char **argv, int argc)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		map = (t_map *)malloc(sizeof(t_map));
		if (ft_read_file(f, argv[i], map) == -1)
		{
			write(2, "Map error", 9);
			write(1, "\n", 1);
			free(map);
		}
		else
		{
			ft_find_solution(map);
			ft_free_map(map);
		}
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_map	*map;
	int		f;

	f = 1;
	if (argc == 1)
	{
		map = (t_map *)malloc(sizeof(t_map));
		if (ft_create_file(f, "terminal_map", map) == -1)
		{
			write(2, "Map error", 9);
			write(1, "\n", 1);
			free(map);
		}
		else
		{
			ft_find_solution(map);
			ft_free_map(map);
		}
	}
	if (argc >= 2)
	{
		ft_more_arguments(map, f, argv, argc);
	}
}
