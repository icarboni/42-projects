/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombieHorde.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 14:34:48 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:09:32 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Zombie.hpp"

Zombie	*zombieHorde(int N, std::string name) {
	int		i = -1;
	Zombie	*horde = new Zombie[N];

	while (++i < N) {
		horde[i].setName(name);
	}
	return (horde);
}