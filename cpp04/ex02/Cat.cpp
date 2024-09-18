/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cat.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:35:11 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:35:13 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Cat.hpp"

Cat::Cat() : type("Cat")
{
    this->brain = new Brain();
    std::cout << "Cat created" << std::endl;
}

Cat::~Cat()
{
    delete this->brain;
    std::cout << "Cat destroyed" << std::endl;
}

Cat::Cat(const Cat &src) : Animal(src)
{
    this->brain = new Brain(*src.getBrain());
    std::cout << "Cat cloned" << std::endl;
}

Cat &Cat::operator=(const Cat &src)
{
    Animal::operator=(src);
    *this->brain = *src.getBrain();

    std::cout << "Cat assigned" << std::endl;
    return (*this);
}

void Cat::makeSound() const
{
    std::cout << "Meow Meow" << std::endl;
}

std::string Cat::getType() const
{
    return (this->type);
}

void Cat::setType(std::string type)
{
    this->type = type;
}

Brain *Cat::getBrain() const
{
    return (this->brain);
}

void Cat::setBrain(Brain *brain)
{
    this->brain = brain;
}