/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   save_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/31 19:58:22 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 15:50:39 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/lib.h"

//int	ft_save_map(int f, t_map *map)
//{
//	int		r;
//	char	c;
//	int		i;
//	int		j;
//
//	r = 1;
//	i = 0;
//	map->matrix = (char **)malloc(map->row * sizeof(char *));
//	while (i < map->row)
//		map->matrix[i++] = (char *)malloc(sizeof(char) * map->col);
//	i = 0;
//	r = read(f, &c, 1);
//	while (i < map->row)
//	{
//		j = 0;
//		while (j < map->col)
//		{
//			r = read(f, &c, 1);
//			(map->matrix)[i][j] = c;
//			j++;
//		}
//		i++;
//		r = read(f, &c, 1);
//	}
//	return (0);
//}

int	ft_save_map(int f, t_map *map)
{
	int		r;
	char	c;
	int		i;
	int		j;

	r = 1;
	i = 0;
	map->matrix = (char **)malloc(map->row * sizeof(char *));
	while (i < map->row)
		map->matrix[i++] = (char *)malloc(sizeof(char) * map->col);
	i = 0;
	j = 0;
	r = read(f, &c, 1);
	while (r != 0)
	{
		r = read(f, &c, 1);
		if (j > (map->col - 1) && c == '\n')
		{
			i++;
			if (i > map->row)
				return (-1);
			j = 0;
		}
		else if (j > (map->col - 1) && c != '\n' && r != 0)
			return (-1);
		else
		{
			(map->matrix)[i][j] = c;
			j++;
		}
	}
	return (0);
}

void	ft_save_range(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	map->range = (int **)malloc(map->row * sizeof(int *));
	while (i < map->row)
	{
		map->range[i] = (int *)malloc(sizeof(int) * map->col);
		while (j < map->col)
		{
			(map->range)[i][j] = 0;
			j++;
		}
		i++;
	}
}

int	ft_save_struct_data(int f, t_map *map, char *num, int col)
{
	int		r;
	char	c;

	r = read(f, &c, 1);
	map->empty = c;
	r = read(f, &c, 1);
	map->obstacle = c;
	r = read(f, &c, 1);
	map->full = c;
	map->row = ft_atoi(num);
	if (map->row < 1)
		return (-1);
	map->col = col;
	map->result_found = 0;
	if (map->empty == map->obstacle
		|| map->empty == map->full
		|| map->full == map->obstacle)
	{
		free(num);
		return (-1);
	}
	return (0);
}
