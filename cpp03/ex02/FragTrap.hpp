/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:40 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:40 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "ClapTrap.hpp"

class FragTrap : public ClapTrap
{
public:
  FragTrap(const std::string &name);
  FragTrap(const FragTrap &src);
  FragTrap(void);
  ~FragTrap(void);

  using ClapTrap::operator=;
  void highFivesGuys(void) const;
};