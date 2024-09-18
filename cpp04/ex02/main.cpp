/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:35:28 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:35:29 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"

int main()
{
    // Abstract class cannot be instantiated
    // Animal *meta = Animal();
    // meta.makeSound();
    // delete meta;

    const Animal *dog = new Dog();
    dog->makeSound();
    delete dog;

    std::cout << "*-------------------*" << std::endl;

    const Animal *cat = new Cat();
    cat->makeSound();
    delete cat;

    return (0);
}