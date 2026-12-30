/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 16:11:40 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/24 16:35:53 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"

Animal::Animal(void) : type("Animal")
{
	std::cout << "Animal default constructor" << std::endl;
	return;
}

Animal::~Animal(void)
{
	std::cout << "Animal destructor" << std::endl;
	return;
}

Animal::Animal(Animal const &other)
{
	std::cout << "Animal copy constructor" << std::endl;
	*this = other;
	return;
}

Animal &Animal::operator=(Animal const &other)
{
	std::cout << "Animal operator=() overload" << std::endl;
	this->type = other.getType();
	*(this->get_brain()) = *(other.get_brain());
	return *this;
}

std::string	Animal::getType(void) const
{
	return (this->type);
}

Brain *Animal::get_brain(void) const
{
	return (NULL);
}
