/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cat.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:34:25 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:34:26 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Animal.hpp"

class Cat : public Animal
{
protected:
    std::string type;

public:
    Cat();
    virtual ~Cat();
    Cat(const Cat &src);
    Cat &operator=(const Cat &src);

    std::string getType() const;
    void setType(std::string type);

    virtual void makeSound() const;

    virtual Brain *getBrain() const;
    void setBrain(Brain *brain);

private:
    Brain *brain;
};