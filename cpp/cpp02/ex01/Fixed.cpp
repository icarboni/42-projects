/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:30:09 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:30:09 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cmath>
#include <iostream>

#include "Fixed.hpp"

/*	--	Constructor	--	*/
Fixed::Fixed(void)
{
	std::cout << "Default constructor called" << std::endl;
	this->value = 0;
}

/*	--	Copy Constructor	--	*/
Fixed::Fixed(Fixed const &src)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = src;
}

/*	--	Integer Constructor	--	*/
Fixed::Fixed(int const num) : value(num << fractBits)
{
	std::cout << "Int constructor called" << std::endl;
	this->value = num << Fixed::fractBits;
}

/*	--	Float Constructor	--	*/
Fixed::Fixed(float const flt) : value(roundf(flt * (1 << fractBits)))
{
	std::cout << "Float constructor called" << std::endl;
	this->value = (int)roundf(flt * (1 << Fixed::fractBits));
}

/*	--	Destructor	--	*/
Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
}

/*	--	Operators	--	*/
Fixed &Fixed::operator=(Fixed const &src)
{
	std::cout << "Assignation operator called" << std::endl;
	if (this != &src)
		this->setRawBits(src.getRawBits());
	return (*this);
}

std::ostream &operator<<(std::ostream &out, const Fixed &nbr)
{
	out << nbr.toFloat();
	return (out);
}

/*	--	Member Function	--	*/
int Fixed::getRawBits(void) const
{
	return (this->value);
}

void Fixed::setRawBits(int const raw)
{
	this->value = raw;
}

int Fixed::toInt(void) const
{
	return (this->value >> Fixed::fractBits);
}

float Fixed::toFloat(void) const
{
	return ((float)this->value / (float)(1 << Fixed::fractBits));
}
