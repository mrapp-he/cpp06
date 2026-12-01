/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/02 13:23:21 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/01 22:13:22 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

Base::~Base() {}

Base* generate(void) {
	switch (std::rand() % 3) {
		case 0:
			return (new A());
		case 1:
			return (new B());
		default:
			return (new C());
	}
}

void identify(Base* p) {
	if (p == NULL)
		return;
	if (dynamic_cast<A*>(p) != NULL)
		std::cout << "A\n";
	else if (dynamic_cast<B*>(p) != NULL)
		std::cout << "B\n";
	else if (dynamic_cast<C*>(p) != NULL)
		std::cout << "C\n";
	else
		std::cout << "Unknown\n";
}

void identify(Base& p) {
	try {
		static_cast<void>(dynamic_cast<A&>(p));
		std::cout << "A\n";
	} catch (...) {
		try {
			static_cast<void>(dynamic_cast<B&>(p));
			std::cout << "B\n";
		} catch (...) {
			try {
				static_cast<void>(dynamic_cast<C&>(p));
				std::cout << "C\n";
			} catch (...) {
				std::cout << "Unknown\n";
			}
		}
	}
}
