/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:15 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:15 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"

int main()
{
  ClapTrap Alwaid("Alwaid");

  /*  --  SETTING UP ALWAID  --  */
  Alwaid.setAttackDamage(7);

  /*  --  CLAPTRAP INFO  --  */
  std::cout << "\n  -- CLAPTRAP APPEARS --  \n";
  std::cout << "-Alwaid Windrunner - The Horde Warchief\n";
  std::cout << "--> HP: " << Alwaid.getHitPoints() << "\n";
  std::cout << "--> EP: " << Alwaid.getEnergyPoints() << "\n";
  std::cout << "--> DPS: " << Alwaid.getAttackDamage() << "\n";
  std::cout << "--> Status: Active" << std::endl;

  /*  --  FIGHT BEGINS  --  */
  std::cout << "\nAlwaid enters Teldrassil burning it to the ground!\n" << std::endl;

  Alwaid.attack("Alliance Troops");
  Alwaid.attack("Alliance Healers");
  Alwaid.takeDamage(5);
  Alwaid.attack("Alliance Healers");
  Alwaid.beRepaired(3);
  Alwaid.attack("Alliance DPS");
  Alwaid.takeDamage(2);
  Alwaid.takeDamage(5);
  Alwaid.attack("Alliance Alwaids");
  Alwaid.beRepaired(4);
  Alwaid.attack("Jaina Proudmoore");

  std::cout << "\nHorde is victorious!\n" << std::endl;
}