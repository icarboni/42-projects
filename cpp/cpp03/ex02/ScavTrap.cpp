/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:28 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:28 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScavTrap.hpp"

ScavTrap::ScavTrap(void) : ClapTrap()
{
	std::cout << "ScavTrap: default constructor called. Using ClapTrap." << std::endl << std::endl;
}

ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name)
{
	std::cout << "ScavTrap " << this->name << ": Created. Using ClapTrap." << std::endl << std::endl;
}

ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other)
{
	std::cout << "ScavTrap: Cloned" << std::endl << std::endl;
}

ScavTrap::~ScavTrap(void)
{
	std::cout << "ScavTrap " << this->name << ": Died." << std::endl << std::endl;
}

void ScavTrap::attack(const std::string& target)
{
	if (this->hitPoints == 0)
	{
		std::cout << "ScavTrap: " << this->name << " has no more hit Points " << std::endl;
		return ;
	}
	if (this->energyPoints < 1)
	{
		std::cout << "ScavTrap: " << this->name << " does not have enough energy to attack" << std::endl << std::endl;
		return ;
	}
	this->energyPoints -= 1;
	std::cout << "ScavTrap: attacks " << target;
	std::cout << " causing " << this->attackDamage << " of damage." << std::endl;
	std::cout << "Energy: " << this->energyPoints << std::endl << std::endl;
}

void	ScavTrap::guardGate(void) const
{
	std::cout << "ScavTrap: " << this->name << " is in gatekeeper mode" << std::endl << std::endl;
}


