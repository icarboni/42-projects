/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/02 17:20:35 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/06 19:53:02 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"
	
int main()
{
	PhoneBook	phonebook;
	std::string	command;

	while (!std::cin.eof())
	{
		std::cout << BMAG << "> Enter ADD, SEARCH or EXIT" << RESET << std::endl;
		std::getline(std::cin, command);
		std::cin.eof();

		if (command== "ADD")
			phonebook.add_contact();
		else if (command == "SEARCH")
			phonebook.search_contact();
		else if (command == "EXIT")
			break;
		else
			if (!std::cin.eof())
				std::cout << REDHB << "Invalid command" << RESET << std::endl << std::endl;
	}
}
