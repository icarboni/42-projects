/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:31:42 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:31:42 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FragTrap.hpp"

int main()
{
  FragTrap temp("Alwaid");
  FragTrap Alwaid("No name");

  /*  --  SETTING UP ALWAID  --  */
  temp.setEnergyPoints(7);
  Alwaid = temp;

  /*  --  FRAGTRAP INFO  --  */
  std::cout << "\n  -- FRAGTRAP APPEARS --  \n";
  std::cout << "-Alwaid Windrunner - The Horde Warchief\n";
  std::cout << "--> HP: " << Alwaid.getHitPoints() << "\n";
  std::cout << "--> EP: " << Alwaid.getEnergyPoints() << "\n";
  std::cout << "--> DPS: " << Alwaid.getAttackDamage() << "\n";
  std::cout << "--> Status: Active" << std::endl;

  /*  --  FIGHT BEGINS  --  */
  std::cout << "\nAlwaid enters Orgrimmar fighting the Alliance!\n" << std::endl;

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