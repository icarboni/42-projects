/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort_int_tab.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/15 00:14:52 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/15 01:14:53 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	ft_swap(int *tab, int c1, int min, int index)
{
	int	s;

	s = *(tab + c1);
	*(tab + c1) = min;
	*(tab + index) = s;
}

void	ft_sort_int_tab(int *tab, int size)
{
	int	c1;
	int	c2;
	int	min;
	int	index;

	c1 = 0;
	c2 = 0;
	while (c1 < (size - 1))
	{	
		min = *(tab + c1);
		c2 = c1 + 1;
		while (c2 < size)
		{
			if (*(tab + c2) < min)
			{
				min = *(tab + c2);
				index = c2;
			}
			c2++;
		}
		if (min != *(tab + c1))
			ft_swap(tab, c1, min, index);
		c1++;
	}
}
