/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Weapon.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 14:39:54 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/06 14:39:55 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Weapon.hpp"

Weapon::Weapon() {
}

Weapon::Weapon(str type) {
	this->type = type;
}

Weapon::~Weapon() {
	
}

const str	&Weapon::getType() const {
	return this->type;
}


void	Weapon::setType(str ntype) {
	this->type = ntype;
}
