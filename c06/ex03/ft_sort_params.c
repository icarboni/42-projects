/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_params.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/24 11:53:58 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/25 12:50:33 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putstr(char *str)
{
	while (str[0] != '\0')
	{
		write(1, str, 1);
		str++;
	}
}

int	ft_strcmp(char *s1, char *s2)
{
	int	c;

	c = 0;
	while (s1[c] == s2[c] && s1[c] != '\0' && s2[c] != '\0')
	{
		c++;
	}
	return (s1[c] - s2[c]);
}

void	ft_sort(int argc, char **argv)
{
	int		c1;
	int		c2;
	char	*min;
	int		index;

	c1 = 0;
	while (c1 < (argc - 1))
	{
		min = *(argv + c1);
		c2 = c1;
		while (++c2 < (argc))
		{
			if (ft_strcmp(argv[c2], min) < 0)
			{
				min = *(argv + c2);
				index = c2;
			}
		}
		if (min != *(argv + c1))
		{
			*(argv + index) = *(argv + c1);
			*(argv + c1) = min;
		}
		c1++;
	}
}

int	main(int argc, char **argv)
{
	int	i;

	i = 0;
	if (argc == 2)
	{
		ft_putstr(argv[1]);
	}
	else if (argc > 2)
	{
		ft_sort(argc, argv);
		i = 1;
		while (i < argc)
		{
			ft_putstr(argv[i]);
			ft_putstr("\n");
			i++;
		}
	}
	return (0);
}
