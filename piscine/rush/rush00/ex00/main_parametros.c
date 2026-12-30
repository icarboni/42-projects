/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_parametros.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/14 16:30:28 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/14 18:02:09 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	rush(int x, int y);
void	ft_putchar(char c);

int	main(int argc, char *argv[])
{
	int	lenght;
	int	width;

	lenght = *argv[1] - 48;
	width = *argv[2] - 48;
	rush(lenght, width);
	return (0);
}
