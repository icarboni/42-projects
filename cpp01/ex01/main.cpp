/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 14:35:02 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:09:22 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Zombie.hpp"

int	main() {
	Zombie	*horde = zombieHorde(5, "Alwaid");
	for (int i = 0; i < 5; i++)
        horde[i].announce();
	delete[] horde;
	return 0;
}