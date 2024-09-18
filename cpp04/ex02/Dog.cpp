/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:35:20 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:35:22 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Dog.hpp"

Dog::Dog() : type("Dog")
{
    this->brain = new Brain();
    std::cout << "Dog created" << std::endl;
}

Dog::~Dog()
{
    delete this->brain;
    std::cout << "Dog destroyed" << std::endl;
}

Dog::Dog(const Dog &src) : Animal(src)
{

    this->brain = new Brain(*src.getBrain());
    std::cout << "Dog cloned" << std::endl;
}

Dog &Dog::operator=(const Dog &src)
{
    Animal::operator=(src);
    *this->brain = *src.getBrain();

    std::cout << "Dog assigned" << std::endl;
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

Brain *Dog::getBrain() const
{
    return (this->brain);
}

void Dog::setBrain(Brain *brain)
{
    this->brain = brain;
}