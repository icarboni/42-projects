/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:30:13 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:30:13 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FIXED_CLASS_H
#define FIXED_CLASS_H

#include <iostream>

class Fixed
{
public:
	Fixed(void);
	Fixed(const Fixed &src);
	Fixed(const int num);
	Fixed(const float flt);
	~Fixed(void);

	Fixed &operator=(Fixed const &src);
	int getRawBits(void) const;
	void setRawBits(int const raw);
	float toFloat(void) const;
	int toInt(void) const;

private:
	int value;
	static const int fractBits = 8;
};

std::ostream &operator<<(std::ostream &out, const Fixed &nbr);

#endif