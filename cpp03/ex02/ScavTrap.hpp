/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:48 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:48 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "ClapTrap.hpp"

class ScavTrap : public ClapTrap
{
public:
  ScavTrap(const std::string &name);
  ScavTrap(const ScavTrap &src);
  ScavTrap(void);
  ~ScavTrap(void);

  using ClapTrap::operator=;

  void attack(const std::string &target);
  void guardGate(void) const;
};