/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DiamondTrap.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:57 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:57 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "DiamondTrap.hpp"

DiamondTrap::DiamondTrap(void) : ClapTrap(), ScavTrap(), FragTrap() {
	this->hitPoints = FragTrap::hitPoints;
	this->energyPoints = ScavTrap::energyPoints;
	this->attackDamage = FragTrap::attackDamage;
}

DiamondTrap::DiamondTrap(const std::string& name)
	: ClapTrap(name + "_clap_name"), ScavTrap(name + "_clap_name"), FragTrap(name + "_clap_name"), name(name) {
	std::cout << "DiamondTrap " << this->name << "is approaching!\n--  Status -> Created  --" << std::endl;

	this->hitPoints = FragTrap::hitPoints;
	this->energyPoints = ScavTrap::energyPoints;
	this->attackDamage = FragTrap::attackDamage;
}

DiamondTrap::DiamondTrap(const DiamondTrap& other) 
	: ClapTrap(other.name + "_clap_trap"), ScavTrap(other.name + "_clap_trap"), FragTrap(other.name + "_clap_trap") {
	std::cout << "DiamondTrap got cloned\n--  Status -> Cloned  --" << std::endl;

	this->name = other.name;
	this->hitPoints = FragTrap::hitPoints;
	this->energyPoints = ScavTrap::energyPoints;
	this->attackDamage = FragTrap::attackDamage;
}

DiamondTrap::~DiamondTrap(void) {
	std::cout << "DiamondTrap " << this->name << " is going to the scrapyard\n--  Status -> Dead  --" << std::endl;
}

void	DiamondTrap::whoAmI(void) {
	std::cout << "DiamondTrap " << this->name << "\n--  DiamondTrap -> " << this->name << "  --"  << std::endl;
	std::cout << "DiamondTrap " << this->name << "\n--  ClapTrap -> " << ClapTrap::name << "  --"  << std::endl;
}