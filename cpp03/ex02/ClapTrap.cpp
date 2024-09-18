/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClapTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:33 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:33 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

ClapTrap::ClapTrap(void) {
  this->hitPoints = 100;
  this->energyPoints = 100;
  this->attackDamage = 30;
}

ClapTrap::ClapTrap(const ClapTrap &src) {
  std::cout << "ClapTrap got cloned\n--  Status -> Cloned  --" << std::endl;

  *this = src;
}

ClapTrap::ClapTrap(std::string name) {
  std::cout << "ClapTrap " << name << " is approaching\n--  Status -> Created --" << std::endl;

  this->name = name;
  this->hitPoints = 10;
  this->energyPoints = 10;
  this->attackDamage = 0;
}

ClapTrap::~ClapTrap(void) {
  std::cout << "ClapTrap " << this->name << " is going to the scrapyard\n--  Status -> Dead  --" << std::endl;
}

ClapTrap &ClapTrap::operator=(const ClapTrap &src) {
  this->setName(src.getName());
  this->setHitPoints(src.getHitPoints());
  this->setEnergyPoints(src.getEnergyPoints());
  this->setAttackDamage(src.getAttackDamage());

  return (*this);
}

const std::string &ClapTrap::getName(void) const {
  return (this->name);
}

unsigned int ClapTrap::getHitPoints(void) const {
  return (this->hitPoints);
}

unsigned int ClapTrap::getEnergyPoints(void) const {
  return (this->energyPoints);
}

unsigned int ClapTrap::getAttackDamage(void) const {
  return (this->attackDamage);
}

void ClapTrap::setName(const std::string &name) {
  this->name = name;
}

void ClapTrap::setHitPoints(unsigned int hitPoints) {
  this->hitPoints = hitPoints;
}

void ClapTrap::setEnergyPoints(unsigned int energyPoints) {
  this->energyPoints = energyPoints;
}

void ClapTrap::setAttackDamage(unsigned int damage) {
  this->attackDamage = damage;
}

void ClapTrap::attack(const std::string &target) {
  if (this->energyPoints < 2) {
    std::cout << "ClapTrap " << this->name << " run out of energy! ";
    std::cout << "\nEP left -> " << this->energyPoints << "\n--  Status -> Exhausted  --" << std::endl;
  } else {
    this->energyPoints -= 2;

    std::cout << "ClapTrap " << this->name << " is attacking " << target;
    std::cout << "\nDamage done -> " << this->attackDamage;
    std::cout << this->name << "\nLost 2 EP - Remaining -> " << this->energyPoints << "\n--  Status -> Attack  --" << std::endl;
  }
}

void ClapTrap::takeDamage(unsigned int amount) {
  if (amount > this->hitPoints) this->hitPoints = 0;
  else this->hitPoints -= amount;

  std::cout << "ClapTrap " << this->name << " took " << amount << " points of damage!";
  std::cout << "\nHP Left -> " << this->hitPoints << "\n--  Status -> Damaged  --" << std::endl;
}

void ClapTrap::beRepaired(unsigned int amount) {
  this->hitPoints += amount;
  
  std::cout << "ClapTrap " << this->name << " got repaired by " << amount << " HP!";
  std::cout << "\nHP Left -> " << this->hitPoints << "\n--  Status -> Repaired  --" << std::endl;
}