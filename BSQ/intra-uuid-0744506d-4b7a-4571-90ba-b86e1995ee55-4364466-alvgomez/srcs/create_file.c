/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_file.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/31 19:59:30 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 14:09:08 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/lib.h"

int	ft_read_terminal(void)
{
	char	c;
	int		f;
	int		i;

	i = 0;
	f = open("terminal_map", O_RDWR | O_APPEND | O_CREAT | O_TRUNC, 0744);
	while (read(0, &c, 1) > 0)
	{
		write(f, &c, 1);
	}
	if (close(f) == -1)
		return (-1);
	return (0);
}

int	ft_create_file(int f, char *file, t_map *map)
{
	int		row_length;
	int		col;

	row_length = 0;
	col = 0;
	ft_read_terminal();
	ft_putstr("\n");
	if (ft_first_line_length(file, &row_length, &col) == -1)
		return (-1);
	f = open(file, O_RDONLY);
	if (f == -1)
		return (-1);
	if ((ft_first_line_elaborate(f, map, row_length, col)) == -1)
		return (-1);
	if (ft_save_map(f, map) == -1)
		return (-1);
	ft_save_range(map);
	if (ft_map_control(map) == -1)
		return (-1);
	return (0);
}
