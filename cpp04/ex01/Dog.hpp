/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Dog.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:34:31 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:34:33 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Animal.hpp"

class Dog : public Animal
{
protected:
    std::string type;

public:
    Dog();
    virtual ~Dog();
    Dog(const Dog &src);
    Dog &operator=(const Dog &src);

    std::string getType() const;
    void setType(std::string type);

    virtual void makeSound() const;

    virtual Brain *getBrain() const;
    void setBrain(Brain *brain);

private:
    Brain *brain;
};