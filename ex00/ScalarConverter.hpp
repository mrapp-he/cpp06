/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 17:05:53 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/01 22:15:49 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <cctype>
# include <cmath>
# include <cstdlib>
# include <iomanip>
# include <iostream>
# include <limits>
# include <string>
# include <cerrno>

class ScalarConverter {
	private:
		enum LiteralType {
			CHAR_LITERAL,
			NUMERIC_LITERAL,
			PSEUDO_LITERAL,
			INVALID_LITERAL
		};

		ScalarConverter();
		~ScalarConverter();
		ScalarConverter(const ScalarConverter&);
		ScalarConverter& operator=(const ScalarConverter&);

		static LiteralType detectLiteralType(const std::string& literal);
		static bool isPseudoLiteral(const std::string& literal);
		static bool isIntegerLiteral(const std::string& literal);
		static bool isFloatLiteral(const std::string& literal);
		static bool isDoubleLiteral(const std::string& literal);
		static bool parseNumber(const std::string& literal, long double& value);

		static void toChar(long double value);
		static void toInt(long double value);
		static void toFloat(long double value);
		static void toDouble(long double value);
		static void toPseudoLiteral(const std::string& literal);
	public:
		static void convert(const std::string& literal);
};

#endif
