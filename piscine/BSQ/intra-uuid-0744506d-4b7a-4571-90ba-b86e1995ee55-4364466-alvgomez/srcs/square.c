/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   square.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/31 16:17:26 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 11:22:56 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/lib.h"

void	ft_change_result(t_map *map, int size, int x, int y)
{
	int	i;
	int	j;

	i = y;
	j = x;
	while (i < (y + size))
	{
		j = x;
		while (j < (x + size))
		{
			(map->matrix)[i][j] = map->full;
				j++;
		}
		i++;
	}
}

int	ft_find_obstacle(t_map *map, int size, int x, int y)
{
	int	n;

	size--;
	n = 0;
	if (x != 0 && y != 0)
		n += (map->range)[y - 1][x - 1];
	if (y != 0)
		n -= (map->range)[y - 1][x + size];
	if (x != 0)
		n -= (map->range)[y + size][x - 1];
	n += (map->range)[y + size][x + size];
	if (n == 0)
		return (0);
	else
		return (1);
}

void	ft_find_square(t_map *map, int size, int x, int y)
{
	if ((y + size) > (map->row - 1))
		return ;
	else if (ft_find_obstacle(map, size, x, y) == 0)
	{
		ft_find_square(map, size + 1, x, y);
		if (map->result_found == 0)
		{
			map->result_found = 1;
			ft_change_result(map, size, x, y);
		}
		return ;
	}	
	else if (ft_find_obstacle(map, size, x, y) != 0
		&& (x + size) < (map->col))
		ft_find_square(map, size, x + 1, y);
	else if (ft_find_obstacle(map, size, x, y) != 0
		&& (x + (size - 1)) == (map->col - 1))
		ft_find_square(map, size, 0, y + 1);
}

void	ft_fill_range(t_map *map)
{
	int	i;
	int	j;
	int	n;

	i = 0;
	while (i < map->row)
	{
		j = 0;
		while (j < map->col)
		{
			n = 0;
			if (i != 0)
				n += (map->range)[i - 1][j];
			if (j != 0)
				n += (map->range)[i][j - 1];
			if (j != 0 && i != 0)
				n -= (map->range)[i - 1][j - 1];
			if ((map->matrix)[i][j] == map->obstacle)
				n++;
			(map->range)[i][j] = n;
			j++;
		}
		i++;
	}
}

void	ft_find_solution(t_map *map)
{
	ft_fill_range(map);
	ft_find_square(map, 1, 0, 0);
	ft_print_map(map);
}
