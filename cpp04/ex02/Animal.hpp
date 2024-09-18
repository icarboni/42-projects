/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Animal.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:35:01 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:35:02 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include "Brain.hpp"

class Animal
{
protected:
    Animal();
    Animal(const Animal &src);
    Animal(std::string const &type);

    std::string type;

public:
    virtual ~Animal();
    Animal &operator=(const Animal &src);

    std::string getType() const;
    void setType(std::string type);

    virtual void makeSound() const;

    virtual Brain *getBrain() const = 0;
};