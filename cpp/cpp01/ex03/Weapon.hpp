/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Weapon.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 14:39:58 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/06 14:39:59 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WEAPON_H
#define WEAPON_H

#include <string>
#include <iostream>

typedef std::string str;

class Weapon {
	public:
		Weapon();
		Weapon(str type);
		~Weapon();

		const str	&getType() const;
		void		setType(str ntype);
	private:
		str	type;
};

#endif