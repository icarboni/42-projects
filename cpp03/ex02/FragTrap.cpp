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

FragTrap::FragTrap(void) : ClapTrap() {}

FragTrap::FragTrap(const std::string &name) : ClapTrap(name) {
  std::cout << "FragTrap " << this->name << " is approaching!\n--  Status -> Created  --" << std::endl;
}

FragTrap::FragTrap(const FragTrap &src) : ClapTrap(src) {
  std::cout << "FragTrap copy-constructor has been called!\n--  Status -> Cloned  --" << std::endl;
}

FragTrap::~FragTrap(void) {
  std::cout << "FragTrap " << this->name << " is going to the scrapyard\n--  Status -> Dead  --" << std::endl;
}

void FragTrap::highFivesGuys(void) const {
  std::cout << "FragTrap " << this->name << " is asking for a high five!\n--  Status -> Excited  --" << std::endl;
}