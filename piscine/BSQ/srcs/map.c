/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/30 19:28:58 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 13:43:02 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/lib.h"

int	ft_map_control(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < map->row)
	{
		j = 0;
		while (j < map->col)
		{
			if ((map->matrix)[i][j] != map->empty
				&& (map->matrix)[i][j] != map->obstacle)
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}

void	ft_print_range(t_map *map)
{
	int	i;
	int	j;
	int	c;

	i = 0;
	j = 0;
	while (i < map->row)
	{
		j = 0;
		while (j < map->col)
		{
			c = (map->range)[i][j] + 48;
			write(1, &c, 1);
			j++;
		}
		i++;
		write(1, "\n", 1);
	}
}

void	ft_print_map(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < map->row)
	{
		j = 0;
		while (j < map->col)
		{
			write(1, &((map->matrix)[i][j]), 1);
			j++;
		}
		i++;
		write(1, "\n", 1);
	}
}

void	ft_free_map(t_map *map)
{
	int	i;

	i = 0;
	while (i < map->row)
	{
		free((map->matrix[i]));
		i++;
	}
	free(map->matrix);
	i = 0;
	while (i < map->row)
	{
		free((map->range[i]));
		i++;
	}
	free(map->range);
	free(map);
}
