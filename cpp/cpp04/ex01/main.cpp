/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 16:11:22 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/24 16:46:03 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"

int	main( void )
{
	Animal *tab[4];
	Brain *cat_brain;
	Brain *dog_brain;

	for (int i = 0; i < 4; i++)
	{
		if (i < 2)
		{
			tab[i] = new Dog();
			tab[i]->makeSound();
		}
		else
		{
			tab[i] = new Cat();
			tab[i]->makeSound();
		}
		std::cout << std::endl;
	}
	dog_brain = tab[0]->get_brain();
	cat_brain = tab[2]->get_brain();
	
	cat_brain->ideas[0] = dog_brain->ideas[0] = "Idea 0";
	cat_brain->ideas[1] = dog_brain->ideas[1] = "Idea 1";
	cat_brain->ideas[2] = dog_brain->ideas[2] = "Idea 2";
	cat_brain->ideas[3] = dog_brain->ideas[3] = "Idea 3";
	cat_brain->ideas[4] = dog_brain->ideas[4] = "[...]";
	
	std::cout << std::endl << std::endl;
	std::cout << tab[0]->get_brain()->ideas[0] << std::endl;
	*(tab[1]) = *(tab[0]);
	std::cout << tab[1]->get_brain()->ideas[1] << std::endl;
	std::cout << std::endl << std::endl;
	std::cout << tab[2]->get_brain()->ideas[2] << std::endl;
	*(tab[3]) = *(tab[2]);
	std::cout << tab[3]->get_brain()->ideas[3] << std::endl;
	std::cout << std::endl << std::endl;

	delete tab[0];
	std::cout << std::endl;
	delete tab[1];
	std::cout << std::endl;
	delete tab[2];
	std::cout << std::endl;
	delete tab[3];
	std::cout << std::endl << std::endl;
	
	const Animal* j = new Dog();
	const Animal* i = new Cat();
	delete j;
	delete i;

	std::cout << std::endl << std::endl;

	Dog a;
	std::cout << std::endl << std::endl;
	Dog b(a);
	std::cout << std::endl << std::endl;

	return (0);
}
