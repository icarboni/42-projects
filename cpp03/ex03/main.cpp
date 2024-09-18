/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:32:21 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:32:21 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "DiamondTrap.hpp"

int main()
{
  DiamondTrap temp("Alwaid");
  DiamondTrap Alwaid("No name");

  /*  --  SETTING UP ALWAID  --  */
  temp.setEnergyPoints(7);
  Alwaid = temp;

  /*  --  DIAMONDTRAP INFO  --  */
  std::cout << "\n  -- DIAMONDTRAP APPEARS --  \n";
  std::cout << "-Alwaid Windrunner - The Horde Warchief\n";
  std::cout << "--> HP: " << Alwaid.getHitPoints() << "\n";
  std::cout << "--> EP: " << Alwaid.getEnergyPoints() << "\n";
  std::cout << "--> DPS: " << Alwaid.getAttackDamage() << "\n";
  std::cout << "--> Status: Active" << std::endl;

  /*  --  FIGHT BEGINS  --  */
  std::cout << "\nAlwaid enters Stormwind fighting the Alliance!\n" << std::endl;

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
  Alwaid.attack("Anduin Wrynn");

  std::cout << "\nHorde is victorious!\n" << std::endl;

  std::cout << "\nAlwaid is approaching his friends!\n" << std::endl;
  Alwaid.highFivesGuys();
  std::cout << "\nAlwaid is high-fiving his friends!\n" << std::endl;

  Alwaid.guardGate();
  std::cout << "\nAlwaid is guarding the gate of Stormwind\n" << std::endl;

  Alwaid.whoAmI();
  std::cout << "\nThe Horde and Alwaid have conquered Stormwind!\n" << std::endl;
}