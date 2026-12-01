/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 21:42:52 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/01 21:12:48 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Serializer.hpp"

int main(void) {
	Data data;
	Data* ptr = &data;
	uintptr_t raw;
	Data* restored;

	data.value = 42;
	std::cout << "before: " << data.value << '\n';
	raw = Serializer::serialize(ptr);
	restored = Serializer::deserialize(raw);
	std::cout << "after: " << restored->value << '\n';
	if (restored == ptr)
		std::cout << "pointer equality: OK\n";
	else
		std::cout << "pointer equality: FAILED\n";
	return (0);
}
