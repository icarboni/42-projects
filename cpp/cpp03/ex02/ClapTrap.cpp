/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/24 22:39:18 by shovsepy          #+#    #+#             */
/*   Updated: 2024/09/23 18:22:34 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

/* Constructors and the Destructor */
ClapTrap::ClapTrap(void)
{
	std::cout << "ClapTrap: Created." << std::endl << std::endl;
	this->hitPoints = 100;
	this->energyPoints = 100;
	this->attackDamage = 30;
}

ClapTrap::ClapTrap(const ClapTrap& other)
{
	std::cout << "ClapTrap: Cloned." << std::endl << std::endl;
	*this = other;  
}

ClapTrap::ClapTrap(std::string name)
{
	std::cout << "ClapTrap " << name << ": Created." << std::endl << std::endl;
	this->name = name;
	this->hitPoints = 100;
	this->energyPoints = 50;
	this->attackDamage = 20;
}

ClapTrap::~ClapTrap(void)
{
	std::cout << "ClapTrap " << this->name << ": Died." << std::endl << std::endl;
}

/* Assignation operator overload */
ClapTrap&			ClapTrap::operator=(const ClapTrap& other)
{
	this->setName(other.getName());
	this->setHitPoints(other.getHitPoints());
	this->setEnergyPoints(other.getEnergyPoints());
	this->setAttackDamage(other.getAttackDamage());

	return (*this);
}

/* Getters and Setters */
const std::string&	ClapTrap::getName(void) const
{
	return (this->name);
}

unsigned int		ClapTrap::getHitPoints(void) const
{
	return (this->hitPoints);
}

unsigned int		ClapTrap::getEnergyPoints(void) const
{
	return (this->energyPoints);
}

unsigned int		ClapTrap::getAttackDamage(void) const
{
	return (this->attackDamage);
}

void				ClapTrap::setName(const std::string& name)
{
	this->name = name;
}

void				ClapTrap::setHitPoints(unsigned int hitPoints)
{
	this->hitPoints = hitPoints;
}

void				ClapTrap::setEnergyPoints(unsigned int energyPoints)
{
	this->energyPoints = energyPoints;
}

void				ClapTrap::setAttackDamage(unsigned int damage)
{
	this->attackDamage = damage;
}

/* Action functions */
void				ClapTrap::attack(const std::string& target)
{
	if (this->hitPoints == 0)
	{
		std::cout << "ClapTrap: " << this->name << " has no more hit Points " << std::endl;
		return ;
	}
	if (this->energyPoints < 1)
	{
		std::cout << "ClapTrap: " << this->name << " does not have enough energy to attack" << std::endl << std::endl;
		return ;
	}
	this->energyPoints -= 1;
	std::cout << "ClapTrap: attacks " << target;
	std::cout << " causing " << this->attackDamage << " of damage." << std::endl;
	std::cout << "Energy: " << this->energyPoints << std::endl << std::endl;
}

void				ClapTrap::takeDamage(unsigned int amount)
{
	if (this->hitPoints == 0)
	{
		std::cout << "ClapTrap: " << this->name << " has no more hit Points " << std::endl;
		return ;
	}
	if (amount > this->hitPoints)
		this->hitPoints = 0;
	else
		this->hitPoints -= amount;
	std::cout << "ClapTrap: takes " << amount << " of damage." << std::endl;
	std::cout << "HitPoints: " << this->hitPoints << std::endl << std::endl;
}

void				ClapTrap::beRepaired(unsigned int amount)
{
	if (this->hitPoints == 0)
	{
		std::cout << "ClapTrap: " << this->name << " has no more hit Points." << std::endl << std::endl;
		return ;
	}
	if (this->energyPoints < 1)
	{
		std::cout << "ClapTrap: " << this->name << " does not have enough energy to repair." << std::endl << std::endl;
		return ;
	}	
	this->hitPoints += amount;
	std::cout << "ClapTrap: got repaired by " << amount << " points." << std::endl;
	std::cout << "HitPoints: " << this->hitPoints << std::endl << std::endl;
}
