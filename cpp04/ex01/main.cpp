/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:34:35 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:34:37 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"

int main()
{
    const Animal *dog = new Dog();
    const Animal *cat = new Cat();

    Brain *brain;
    brain = dog->getBrain();
    brain->setIdea(0, "I want to eat some sausages");
    brain->setIdea(1, "I want to play with a ball");

    brain = cat->getBrain();
    brain->setIdea(0, "I want to eat some Churu");
    brain->setIdea(1, "I want to play with a mouse");

    const Animal *dog2 = new Dog(*static_cast<const Dog *>(dog));
    const Animal *cat2 = new Cat(*static_cast<const Cat *>(cat));

    std::cout << "Dog idea 0: " << dog->getBrain()->getIdea(0) << std::endl;
    std::cout << "Dog idea 1: " << dog->getBrain()->getIdea(1) << std::endl;

    std::cout << "*-------------------*" << std::endl;

    std::cout << "Dog2 idea 0: " << dog2->getBrain()->getIdea(0) << std::endl;
    std::cout << "Dog2 idea 1: " << dog2->getBrain()->getIdea(1) << std::endl;

    std::cout << "*-------------------*" << std::endl;

    std::cout << "Cat idea 0: " << cat->getBrain()->getIdea(0) << std::endl;
    std::cout << "Cat idea 1: " << cat->getBrain()->getIdea(1) << std::endl;

    std::cout << "*-------------------*" << std::endl;

    std::cout << "Cat2 idea 0: " << cat2->getBrain()->getIdea(0) << std::endl;
    std::cout << "Cat2 idea 1: " << cat2->getBrain()->getIdea(1) << std::endl;

    delete dog;
    delete cat;
    delete dog2;
    delete cat2;

    return (0);
}