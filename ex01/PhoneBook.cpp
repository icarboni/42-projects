/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PhoneBook.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/02 17:18:24 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/06 19:56:42 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"

void	print_name(std::string str)
{
	unsigned int j;

	j = 0;
	if (str.length() > 10)
	{
		std::cout << str.substr(0, 9);
		std::cout << ".";
	}
	else
	{
		j = 0;
		while (j++ < 10 - str.length())
			std::cout << " ";
		std::cout << str;
	}
}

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

int 	PhoneBook::get_size() const
{
	return (this->size);
}

void	PhoneBook::add_contact()
{
	int	index;
	std::string	firstName;
	std::string	lastName;
	std::string	nickname;
	std::string	phoneNumber;
	std::string	darkestSecret;

	firstName = "";
	lastName = "";
	nickname = "";
	phoneNumber = "";
	darkestSecret = "";

	std::cout << std::endl << BMAG << ">> Enter Contact Information" << RESET << std::endl;			
	while (firstName == "" && !std::cin.eof())
	{
		std::cout << "First Name: ";
		std::getline(std::cin, firstName);
		std::cin.eof();
	}
	while (lastName == "" && !std::cin.eof())
	{
	std::cout << "Last Name: ";
	std::getline(std::cin, lastName);
	std::cin.eof();
	}
	while (nickname == "" && !std::cin.eof())
	{
		std::cout << "NickName: ";
		std::getline(std::cin, nickname);
		std::cin.eof();
	}
	while((!is_valid_number(phoneNumber) || phoneNumber == "") && !std::cin.eof())
	{
		std::cout << "Phone Number: ";
		std::getline(std::cin, phoneNumber);
		std::cin.eof();
		if (is_valid_number(phoneNumber) || phoneNumber == "")
			break;
		else
			std::cout << "Please input a valid number" << std::endl;
	}
	while (darkestSecret == "" && !std::cin.eof())
	{
		std::cout << "Darkest Secret: ";
		std::getline(std::cin, darkestSecret);
		std::cin.eof();
	}
	if (std::cin.eof())
		return ;

	index = this->index;
	this->contacts[index].set_firstname(firstName);
	this->contacts[index].set_lastname(lastName);
	this->contacts[index].set_nickname(nickname);
	this->contacts[index].set_number(phoneNumber);
	this->contacts[index].set_secret(darkestSecret);
	this->index = (index + 1) % 8;

	if (this->size < 8)
		this->size++;
		
	std::cout << GRNB << "Contact Added Successfully!" << RESET << std::endl << std::endl;	
}

void	PhoneBook::display_contact(int i) const
{
	std::cout << CYN;
	std::cout << "+----------+----------+----------+----------+" << std::endl;
	std::cout << "|  Contact information for specified index  |" << std::endl;
	std::cout << "+----------+----------+----------+----------+" << std::endl;
	std::cout << "First Name: " << this->contacts[i].get_firstname() << std::endl;
	std::cout << "Last Name: " << this->contacts[i].get_lastname() << std::endl;
	std::cout << "Nickname: " << this->contacts[i].get_nickname() << std::endl;
	std::cout << "Number: " << this->contacts[i].get_number() << std::endl;
	std::cout << "Darkest Secret: " << this->contacts[i].get_secret() << std::endl << std::endl;
	std::cout << RESET;
}

void PhoneBook::search_contact()
{
	int 		index;
	std::string	input;
	
	display_phonebook();
	std::cout << std::endl << "Insert Index: ";
	std::cin >> index;
	if (std::cin.eof())
		return ;
	if (std::cin.fail() || index < 0 || index >= get_size())
	{
		std::cout << REDHB << "Invalid Index!" << RESET << std::endl << std::endl;
		std::cin.clear();
		std::getline(std::cin, input);
		return ;
	}
	display_contact(index);
	std::cin.clear();
	std::getline(std::cin, input);
}

void	PhoneBook::display_phonebook() const
{
	int i;

	i = 0;
	std::cout << CYN;
	std::cout << "+----------+----------+----------+----------+" << std::endl;
	std::cout << "|     index|first name| last name|  nickname|" << std::endl;
	std::cout << "+----------+----------+----------+----------+" << std::endl;
	while (i < this->size)
	{
		std::cout << "|         ";
		std::cout << i;
		std::cout << "|";
		print_name(this->contacts[i].get_firstname());
		std::cout << "|";
		print_name(this->contacts[i].get_lastname());
		std::cout << "|";
		print_name(this->contacts[i].get_nickname());
		std::cout << "|" << std::endl;
		i++;
	}
	std::cout << "+----------+----------+----------+----------+" << std::endl;
	std::cout << RESET;
}
