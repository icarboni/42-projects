/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:37 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:37 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FragTrap.hpp"

FragTrap::FragTrap(void) : ClapTrap() {
  std::cout << "FragTrap: default constructor called. Using ClapTrap." << std::endl << std::endl;
}

FragTrap::FragTrap(const std::string &name) : ClapTrap(name) {
  std::cout << "FragTrap: " << this->name << " Created. Using ClapTrap." << std::endl  << std::endl;
}

FragTrap::FragTrap(const FragTrap &src) : ClapTrap(src) {
  std::cout << "FragTrap: Cloned"  << std::endl << std::endl;
}

FragTrap::~FragTrap(void) {
  std::cout << "FragTrap: " << this->name << " has been destroyed." << std::endl  << std::endl;
}

void FragTrap::highFivesGuys(void) const {
  std::cout << "FragTrap: " << this->name << " is asking for a high five!"  << std::endl << std::endl;
}