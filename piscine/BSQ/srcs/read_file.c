/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/30 17:34:09 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 14:08:41 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/lib.h"

int	ft_first_line_elaborate(int f, t_map *map, int length, int col)
{
	int		i;
	char	c;
	int		r;
	char	*num;

	i = 0;
	if (length < 4)
		return (-1);
	length = (length - 4);
	num = (char *)malloc(sizeof(char) * length);
	while (i < length)
	{
		r = read(f, &c, 1);
		if (!(c >= '0' && c <= '9'))
			return (-1);
		num[i] = c;
		i++;
	}
	if (ft_save_struct_data(f, map, num, col) == -1)
		return (-1);
	free(num);
	return (0);
}

int	ft_first_line_length(char *file, int *row_length, int *col)
{
	int		r;
	int		f;
	char	c;

	r = 1;
	f = open(file, O_RDONLY);
	if (f == -1)
		return (-1);
	while (r != 0 && c != '\n')
	{
		r = read(f, &c, 1);
		(*row_length)++;
	}
	if (read(f, &c, 1) == 0)
		return (-1);
	while (r != 0 && c != '\n')
	{
		r = read(f, &c, 1);
		(*col)++;
	}
	if (close(f) == -1)
		return (-1);
	return (0);
}

int	ft_read_file(int f, char *file, t_map *map)
{
	int		row_length;
	int		col;

	row_length = 0;
	col = 0;
	if (ft_first_line_length(file, &row_length, &col) == -1)
		return (-1);
	f = open(file, O_RDONLY);
	if (f == -1)
		return (-1);
	if ((ft_first_line_elaborate(f, map, row_length, col) == -1))
		return (-1);
	if (ft_save_map(f, map) == -1)
		return (-1);
	ft_save_range(map);
	if (ft_map_control(map) == -1)
		return (-1);
	return (0);
}
