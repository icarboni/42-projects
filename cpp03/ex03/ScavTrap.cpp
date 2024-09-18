/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:32:58 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:32:58 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScavTrap.hpp"

ScavTrap::ScavTrap(void) : ClapTrap() {}

ScavTrap::ScavTrap(const std::string &name) : ClapTrap(name) {
  std::cout << "ScavTrap " << name << " is approaching\n--  Status -> Created --" << std::endl;
}

ScavTrap::ScavTrap(const ScavTrap &src) : ClapTrap(src) {
  std::cout << "ScavTrap " << this->name << " got cloned\n--  Status -> Cloned  --" << std::endl;
}

ScavTrap::~ScavTrap(void) {
  std::cout << "ScavTrap " << this->name << " goes to the scrapyard\n--  Status -> Dead  --" << std::endl;
}

void ScavTrap::attack(const std::string &target) {
  if (this->energyPoints < 5) {
    std::cout << "ScavTrap " << this->name << " ran out of energy";
    std::cout << "\nEP Left -> " << this->energyPoints << "\n--  Status -> Exhausted  --" << std::endl;
  }
  else {
    this->energyPoints -= 5;

    std::cout << "ScavTrap " << this->name << " is attacking " << target;
    std::cout << "\nDamage Done -> " << this->attackDamage;
    std::cout << "\nEP Left -> " << this->energyPoints << "\n--  Status -> Attack  --" << std::endl;
  }
}

void ScavTrap::guardGate(void) const {
  std::cout << "ScavTrap " << this->name << " is guarding the gate";
  std::cout << "\n--  Status -> Guarding  --" << std::endl;
}