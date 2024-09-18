/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/06 14:35:57 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:26:34 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

typedef std::string str;

void	getNewLine(str &line, str s1, str s2) {
	size_t	startPos = 0;

	while ((startPos = line.find(s1, startPos)) != str::npos) {
		line = line.substr(0, startPos) + s2 + line.substr(startPos + s1.length());
		startPos += s2.length();
	}
}

int	main(int ac, char **av) {
	if (ac != 4) {
		std::cout << "Usage : ./replace file_in string1 string2";
		return 0;
	}
	
	str				in_file = av[1];
	str				s1 = av[2];
	str				s2 = av[3];
	str				line;
	str				out_file = in_file + ".replace";

	std::ifstream	input(in_file.c_str());
	std::ofstream	output(out_file.c_str());
	
	if (input.is_open()) {
		while (std::getline(input, line)) {
			getNewLine(line, s1, s2);
			output << line;
			if (!input.eof())
				output << std::endl;
		}
		input.close();
		output.close();
	}
	else
		std::cout << "Error: cannot open file." << std::endl;
	return 0;
}