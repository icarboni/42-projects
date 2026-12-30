/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 16:09:35 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/24 16:35:39 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"

Animal::Animal(void)
{
	std::cout << "Animal default constructor" << std::endl;
	return;
}

Animal::Animal(std::string const &type) : type(type)
{
	std::cout << "Animal default constructor: type " << type << std::endl;
	return;
}

Animal::~Animal(void)
{
	std::cout << "Animal destructor" << std::endl;
	return;
}

Animal::Animal(Animal const &other) : type(other.type)
{
	std::cout << "Animal copy constructor" << std::endl;
	return;
}

Animal &Animal::operator=(Animal const &other)
{
	std::cout << "Animal operator=() overload" << std::endl;
	type = other.type;
	return *this;
}

void	Animal::makeSound(void) const
{
	std::cout << "Some noise" << std::endl;
}

std::string	Animal::getType(void) const
{
	return (type);
}
