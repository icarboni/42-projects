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
  FragTrap Ilenia("Ilenia");

  std::cout << "HitPoints: " << Ilenia.getHitPoints() << std::endl;
  std::cout << "EnergyPoints: " << Ilenia.getEnergyPoints() << std::endl;
  std::cout << "Attack Damage: " << Ilenia.getAttackDamage()  << std::endl << std::endl;

  Ilenia.attack("Norminette");
	Ilenia.attack("Cub3D");
	Ilenia.takeDamage(3);
	Ilenia.takeDamage(4);
	Ilenia.beRepaired(10);
	Ilenia.attack("Minishell");
	Ilenia.attack("Inception");
	Ilenia.highFivesGuys();
	return (0);

}