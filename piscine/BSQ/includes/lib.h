/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lib.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/30 17:20:42 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 14:09:35 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#	ifndef LIB_H
# define LIB_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>

typedef struct s_map {
	int		row;
	int		col;
	char	empty;
	char	obstacle;
	char	full;
	char	**matrix;
	int		**range;
	int		result_found;
}	t_map;

void	ft_more_arguments(t_map *map, int f, char **argv, int argc);

int		ft_read_terminal(void);
int		ft_create_file(int f, char *file, t_map *map);

int		ft_map_control(t_map *map);
void	ft_print_range(t_map *map);
void	ft_print_map(t_map *map);
void	ft_free_map(t_map *map);

int		ft_first_line_elaborate(int f, t_map *map, int length, int col);
int		ft_first_line_length(char *file, int *row_length, int *col);
int		ft_read_file(int f, char *file, t_map *map);

int		ft_save_map(int f, t_map *map);
void	ft_save_range(t_map *map);
int		ft_save_struct_data(int f, t_map *map, char *num, int col);

void	ft_change_result(t_map *map, int size, int x, int y);
int		ft_find_obstacle(t_map *map, int size, int x, int y);
void	ft_find_square(t_map *map, int size, int x, int y);
void	ft_fill_range(t_map *map);
void	ft_find_solution(t_map *map);

int		ft_atoi(char *str);
void	ft_putstr(char *str);

#endif
