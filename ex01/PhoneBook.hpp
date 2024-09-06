/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PhoneBook.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/02 17:18:30 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/06 19:55:50 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Contact.hpp"
#include <iostream>

class PhoneBook {
private:
	Contact	contacts[8];
	int 	size;
	int 	index;
public:
	PhoneBook() : size (0), index (0) {}
	int 	get_size(void) const;
	void	add_contact();
	void	search_contact();
	void	display_contact(int i) const;
	void	display_phonebook(void) const;
};

#define BMAG "\e[1;35m"
#define REDHB "\e[0;101m"
#define CYN "\e[0;36m"
#define GRNB "\e[42m"
#define RESET "\e[0m"