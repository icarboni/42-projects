/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 16:09:54 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/24 16:22:44 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#pragma once

#include <iostream>
#include <string>

class Animal
{
	protected :

	std::string type;

	public :

	Animal();
	Animal(const std::string &type);
	virtual ~Animal();
	Animal(const Animal &other);
	virtual Animal &operator=(const Animal &other);

	virtual void makeSound() const;

	std::string getType() const;
};
