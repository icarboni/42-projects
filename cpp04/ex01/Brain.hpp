/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Brain.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 17:34:16 by icarboni          #+#    #+#             */
/*   Updated: 2024/09/18 17:34:18 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>

class Brain
{
protected:
    std::string ideas[100];

public:
    Brain();
    virtual ~Brain();
    Brain(const Brain &src);
    Brain &operator=(const Brain &src);

    std::string getIdea(int index) const;
    void setIdea(int index, std::string idea);
};