/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 17:06:22 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/01 23:29:46 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter() {}

ScalarConverter::~ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& other) {
	(void)other;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other) {
	(void)other;
	return (*this);
}

bool ScalarConverter::isPseudoLiteral(const std::string& literal) {
	return (literal == "nan" || literal == "nanf"
		|| literal == "+inf" || literal == "+inff"
		|| literal == "-inf" || literal == "-inff");
}

bool ScalarConverter::isIntegerLiteral(const std::string& literal) {
	if (literal.empty())
		return (false);

	std::string::size_type i = 0;
	if (literal[i] == '+' || literal[i] == '-')
		++i;
	if (i == literal.size())
		return (false);
	for (; i < literal.size(); ++i) {
		if (!std::isdigit(static_cast<unsigned char>(literal[i])))
			return (false);
	}
	return (true);
}

bool ScalarConverter::isFloatLiteral(const std::string& literal) {
	if (literal.empty()
		|| (literal[literal.size() - 1] != 'f' && literal[literal.size() - 1] != 'F'))
		return (false);

	std::string number = literal.substr(0, literal.size() - 1);
	if (number.empty())
		return (false);

	std::string::size_type i = 0;
	if (number[i] == '+' || number[i] == '-')
		++i;
	bool hasDigit = false;
	bool hasDot = false;
	for (; i < number.size(); ++i) {
		if (std::isdigit(static_cast<unsigned char>(number[i])))
			hasDigit = true;
		else if (number[i] == '.' && !hasDot)
			hasDot = true;
		else
			return (false);
	}
	return (hasDigit && hasDot);
}

bool ScalarConverter::isDoubleLiteral(const std::string& literal) {
	if (literal.empty())
		return (false);

	std::string::size_type i = 0;
	if (literal[i] == '+' || literal[i] == '-')
		++i;
	bool hasDigit = false;
	bool hasDot = false;
	for (; i < literal.size(); ++i) {
		if (std::isdigit(static_cast<unsigned char>(literal[i])))
			hasDigit = true;
		else if (literal[i] == '.' && !hasDot)
			hasDot = true;
		else
			return (false);
	}
	return (hasDigit && hasDot);
}

ScalarConverter::LiteralType ScalarConverter::detectLiteralType(const std::string& literal) {
	if (isPseudoLiteral(literal))
		return (PSEUDO_LITERAL);
	if (literal.size() == 1 && !std::isdigit(static_cast<unsigned char>(literal[0])))
		return (CHAR_LITERAL);
	if (isIntegerLiteral(literal) || isFloatLiteral(literal) || isDoubleLiteral(literal))
		return (NUMERIC_LITERAL);
	return (INVALID_LITERAL);
}

bool ScalarConverter::parseNumber(const std::string& literal, long double& value) {
	std::string number = literal;
	if (number.size() > 1
		&& (number[number.size() - 1] == 'f' || number[number.size() - 1] == 'F'))
		number.erase(number.size() - 1);

	errno = 0;
	char* end = NULL;
	value = std::strtold(number.c_str(), &end);
	if (errno == ERANGE || end == number.c_str() || *end != '\0') {
		std::cout << "char: impossible\n";
		std::cout << "int: impossible\n";
		std::cout << "float: impossible\n";
		std::cout << "double: impossible\n";
		return (false);
	}
	return (true);
}

void ScalarConverter::toChar(long double value) {
	if (std::isnan(static_cast<double>(value))
		|| std::isinf(static_cast<double>(value))
		|| value < 0 || value > 127)
		std::cout << "char: impossible\n";
	else {
		int c = static_cast<int>(value);
		if (c >= 32 && c <= 126)
			std::cout << "char: '" << static_cast<char>(c) << "'\n";
		else
			std::cout << "char: Non displayable\n";
	}
}

void ScalarConverter::toInt(long double value) {
	if (std::isnan(static_cast<double>(value))
		|| std::isinf(static_cast<double>(value))
		|| value < std::numeric_limits<int>::min()
		|| value > std::numeric_limits<int>::max())
		std::cout << "int: impossible\n";
	else
		std::cout << "int: " << static_cast<int>(value) << '\n';
}

void ScalarConverter::toFloat(long double value) {
	if (std::isnan(static_cast<double>(value)))
		std::cout << "float: nanf\n";
	else if (std::isinf(static_cast<double>(value))) {
		if (value > 0)
			std::cout << "float: +inff\n";
		else
			std::cout << "float: -inff\n";
	} else if (value < -std::numeric_limits<float>::max()
		|| value > std::numeric_limits<float>::max())
		std::cout << "float: impossible\n";
	else
		std::cout << "float: " << std::fixed << std::setprecision(1)
			<< static_cast<float>(value) << "f\n";
}

void ScalarConverter::toDouble(long double value) {
	if (std::isnan(static_cast<double>(value)))
		std::cout << "double: nan\n";
	else if (std::isinf(static_cast<double>(value))) {
		if (value > 0)
			std::cout << "double: +inf\n";
		else
			std::cout << "double: -inf\n";
	} else if (value < -std::numeric_limits<double>::max()
		|| value > std::numeric_limits<double>::max())
		std::cout << "double: impossible\n";
	else
		std::cout << "double: " << std::fixed << std::setprecision(1)
			<< static_cast<double>(value) << '\n';
}

void ScalarConverter::toPseudoLiteral(const std::string& literal) {
	std::cout << "char: impossible\n";
	std::cout << "int: impossible\n";

	if (literal == "nan" || literal == "nanf")
		std::cout << "float: nanf\ndouble: nan\n";
	else if (literal == "+inf" || literal == "+inff")
		std::cout << "float: +inff\ndouble: +inf\n";
	else
		std::cout << "float: -inff\ndouble: -inf\n";
}

void ScalarConverter::convert(const std::string& literal) {
	LiteralType type = detectLiteralType(literal);

	if (type == PSEUDO_LITERAL) {
		toPseudoLiteral(literal);
		return;
	}
	if (type == CHAR_LITERAL || type == NUMERIC_LITERAL) {
		long double value;
		if (type == CHAR_LITERAL)
			value = static_cast<unsigned char>(literal[0]);
		else if (!parseNumber(literal, value))
			return;
		toChar(value);
		toInt(value);
		toFloat(value);
		toDouble(value);
		return;
	}
	if (type == INVALID_LITERAL) {
		std::cout << "char: impossible\n";
		std::cout << "int: impossible\n";
		std::cout << "float: impossible\n";
		std::cout << "double: impossible\n";
	}
}
