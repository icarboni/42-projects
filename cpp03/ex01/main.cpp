/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/23 17:15:53 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/23 18:11:28 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ClapTrap.hpp"
#include "ScavTrap.hpp"

int	main()
{
	ScavTrap	Ilenia("Ilenia");
	
	std::cout << "Hitpoints: " << Ilenia.getHitPoints() << std::endl;
	std::cout << "Energy: " << Ilenia.getEnergyPoints() << std::endl;
	std::cout << "Attack Damage: " << Ilenia.getAttackDamage() << std::endl << std::endl;

	Ilenia.attack("Norminette");
	Ilenia.attack("Cub3D");
	Ilenia.takeDamage(3);
	Ilenia.takeDamage(4);
	Ilenia.beRepaired(10);
	Ilenia.attack("Minishell");
	Ilenia.attack("Inception");
	Ilenia.guardGate();
	return (0);
}
