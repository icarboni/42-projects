/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:33:46 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:33:47 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Dog.hpp"

Dog::Dog() : type("Dog")
{
    std::cout << "Dog created" << std::endl;
}

Dog::~Dog()
{
    std::cout << "Dog destroyed" << std::endl;
}

Dog::Dog(const Dog &src) : Animal(src)
{
    std::cout << "Dog cloned" << std::endl;
    *this = src;
}

Dog &Dog::operator=(const Dog &src)
{
    if (this != &src)
        this->type = src.type;
    return (*this);
}

void Dog::makeSound() const
{
    std::cout << "Woof Woof" << std::endl;
}

std::string Dog::getType() const
{
    return (this->type);
}

void Dog::setType(std::string type)
{
    this->type = type;
}