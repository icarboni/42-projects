/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:25 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:25 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScavTrap.hpp"

int main()
{
  ScavTrap temp("Alwaid");
  ScavTrap Alwaid("No name");

  /*  --  SETTING UP ALWAID  --  */
  temp.setAttackDamage(77);
  Alwaid = temp;

  /*  --  SCAVTRAP INFO  --  */
  std::cout << "\n  -- SCAVTRAP APPEARS --  \n";
  std::cout << "-Alwaid Windrunner - The Horde Warchief\n";
  std::cout << "--> HP: " << Alwaid.getHitPoints() << "\n";
  std::cout << "--> EP: " << Alwaid.getEnergyPoints() << "\n";
  std::cout << "--> DPS: " << Alwaid.getAttackDamage() << "\n";
  std::cout << "--> Status: Active" << std::endl;

  /*  --  FIGHT BEGINS  --  */
  std::cout << "\nAlwaid enters Undercity fighting the Alliance!\n" << std::endl;

  Alwaid.attack("Alliance Troops");
  Alwaid.attack("Alliance Healers");
  Alwaid.takeDamage(55);
  Alwaid.attack("Alliance Healers");
  Alwaid.beRepaired(33);
  Alwaid.attack("Alliance DPS");
  Alwaid.takeDamage(22);
  Alwaid.takeDamage(55);
  Alwaid.attack("Alliance Alwaids");
  Alwaid.beRepaired(44);
  Alwaid.attack("Jaina Proudmoore");

  std::cout << "\nHorde is victorious!\n" << std::endl;
  Alwaid.guardGate();
  std::cout << "\nAlwaid is guarding the gate of Undercity\n" << std::endl;
}