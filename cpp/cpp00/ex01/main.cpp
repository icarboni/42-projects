/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/02 17:20:35 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/06 14:26:34 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"

static int      is_valid_number(std::string number)
{
        int     i;

        i = 0;
		if (number == "")
			return (0);
        while (number[i])
        {
                if (number[i] == ' ')
                {
                        i++;
                        continue;
                }
                if (number[i] < '0' || number[i] > '9')
                        return (0);
                i++;
        }
        return (1);
}

int main()
{
	PhoneBook	phonebook;
	std::string	data[5];
	std::string	input;
	int 		index;

	while (!std::cin.eof())
	{
		std::cout << "Enter ADD, SEARCH or EXIT\n";
		std::cout << "PhoneBook>\n";
		std::getline(std::cin, input);
		std::cin.eof();

		if (input == "ADD")
		{
			std::cout << "\nEnter Contact Information" << std::endl;
			while (data[0] == "" && !std::cin.eof())
			{
				std::cout << "First Name: ";
				std::getline(std::cin, data[0]);
				std::cin.eof();
			}
			while (data[1] == "" && !std::cin.eof())
			{
				std::cout << "Last Name: ";
				std::getline(std::cin, data[1]);
				std::cin.eof();
			}
			while (data[2] == "" && !std::cin.eof())
			{
				std::cout << "NickName: ";
				std::getline(std::cin, data[2]);
				std::cin.eof();
			}
			while((!is_valid_number(data[3]) || data[3] == "") && !std::cin.eof())
			{
				std::cout << "Phone Number: ";
				std::getline(std::cin, data[3]);
				std::cin.eof();
				if (is_valid_number(data[3]))
					break;
				else
					std::cout << "Please input a valid number" << std::endl;
			}
			while (data[4] == "" && !std::cin.eof())
			{
				std::cout << "Darkest Secret: ";
				std::getline(std::cin, data[4]);
				std::cin.eof();
			}
			phonebook.add_contact(data);
			std::cout << "Contact Added Successfully!\n" << std::endl;
		}
		else if (input == "SEARCH")
		{
			phonebook.display_phonebook();
			std::cout << "\nInsert Index: ";
			std::cin >> index;
			if (std::cin.fail() || index < 0 || index >= phonebook.get_size())
			{
				std::cout << "Invalid Index!\n" << std::endl;
				std::cin.clear();
				std::getline(std::cin, input);
				continue;
			}
			phonebook.display_contact(index);
			std::cin.clear();
			std::getline(std::cin, input);
			continue;
		}
		else if (input == "EXIT")
			break;
		else
			std::cout << "Invalid command\n" << std::endl;
	}
}
