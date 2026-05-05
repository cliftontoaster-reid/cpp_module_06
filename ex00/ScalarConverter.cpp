/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 11:21:04 by lfiorell          #+#    #+#             */
/*   Updated: 2026/04/07 11:21:04 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

#include <cerrno>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <limits>

SpecialLiteral::SpecialLiteral(const char* s, float f)
    : str(s), isFloat(true), floatValue(f) {}

SpecialLiteral::SpecialLiteral(const char* s, double d)
    : str(s), isFloat(false), doubleValue(d) {}

SpecialLiteral::~SpecialLiteral() {}

bool SpecialLiteral::getIsFloat() const { return isFloat; }

float SpecialLiteral::getFloatValue() const {
  if (!isFloat) {
    return static_cast<float>(doubleValue);
  }
  return floatValue;
}

double SpecialLiteral::getDoubleValue() const {
  if (isFloat) {
    return static_cast<double>(floatValue);
  }
  return doubleValue;
}

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter&) {}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter&) {
  return *this;
}

ScalarConverter::~ScalarConverter() {}

bool parseIntLiteral(const std::string& literal, int& value) {
  char* end = 0;
  long parsed = 0;

  errno = 0;
  parsed = std::strtol(literal.c_str(), &end, 10);
  if (end == literal.c_str() || *end != '\0' || errno == ERANGE ||
      parsed < INT_MIN || parsed > INT_MAX) {
    return false;
  }
  value = static_cast<int>(parsed);
  return true;
}

bool parseDoubleLiteral(const std::string& literal, double& value) {
  char* end = 0;

  errno = 0;
  value = std::strtod(literal.c_str(), &end);
  if (end == literal.c_str() || *end != '\0' || errno == ERANGE) {
    return false;
  }
  return true;
}

bool parseFloatLiteral(const std::string& literal, float& value) {
  std::string number;
  double parsed = 0.0;

  if (literal.empty() || literal[literal.length() - 1] != 'f') {
    return false;
  }
  number = literal.substr(0, literal.length() - 1);
  if (!parseDoubleLiteral(number, parsed)) {
    return false;
  }
  value = static_cast<float>(parsed);
  return true;
}

// -------------------------------------------------------------------
// Implementation of the static method
// -------------------------------------------------------------------
void ScalarConverter::convert(const std::string& literal) {
  bool isChar = false;
  bool isInt = false;
  bool isFloat = false;
  bool isDouble = false;

  bool isDone = false;

  // Value stored as uint64_t to hold the raw bits
  char charValue = 0;
  int intValue = 0;
  float floatValue = 0.0f;
  double doubleValue = 0.0;

  switch (literal.length()) {
    case 1:
      if (std::isprint(literal[0]) && !std::isdigit(literal[0])) {
        isChar = true;
        charValue = literal[0];
        isDone = true;
      } else if (std::isdigit(literal[0])) {
        isInt = true;
        intValue = literal[0] - '0';
        isDone = true;
      }
      break;
    case 3:
      if (literal[0] == '\'' && literal[2] == '\'') {
        isChar = true;
        charValue = literal[1];
        isDone = true;
      }
      break;
  }

  if (!isDone) {
    const SpecialLiteral specialLiterals[] = {
        SpecialLiteral("nanf", NAN),       SpecialLiteral("nan", NAN),
        SpecialLiteral("inf", INFINITY),   SpecialLiteral("+inf", INFINITY),
        SpecialLiteral("-inf", -INFINITY), SpecialLiteral("+inff", INFINITY),
        SpecialLiteral("-inff", -INFINITY)};

    for (size_t i = 0; i < sizeof(specialLiterals) / sizeof(specialLiterals[0]);
         ++i) {
      if (literal == specialLiterals[i].str) {
        if (specialLiterals[i].getIsFloat()) {
          isFloat = true;
          floatValue = specialLiterals[i].getFloatValue();
        } else {
          isDouble = true;
          isDone = true;
          doubleValue = specialLiterals[i].getDoubleValue();
        }
        isDone = true;
        break;
      }
    }
  }

  // If not done yet, we try to parse as float or double, then int
  if (!isDone) {
    if (!literal.empty() && literal[literal.length() - 1] == 'f') {
      if (parseFloatLiteral(literal, floatValue)) {
        isFloat = true;
      }
    } else if (literal.find('.') != std::string::npos) {
      if (parseDoubleLiteral(literal, doubleValue)) {
        isDouble = true;
      }
    } else {
      if (parseIntLiteral(literal, intValue)) {
        isInt = true;
      }
    }
  }

  if (isChar) {
    std::cout << "char: '" << charValue << "'" << std::endl;
    std::cout << "int: " << static_cast<int>(charValue) << std::endl;
    std::cout << "float: " << static_cast<float>(charValue) << "f" << std::endl;
    std::cout << "double: " << static_cast<double>(charValue) << std::endl;
  } else if (isInt) {
    std::cout << "char: ";
    if (std::isprint(intValue)) {
      std::cout << "'" << static_cast<char>(intValue) << "'";
    } else {
      std::cout << "Non displayable";
    }
    std::cout << std::endl;

    std::cout << "int: " << intValue << std::endl;
    std::cout << "float: " << static_cast<float>(intValue) << "f" << std::endl;
    std::cout << "double: " << static_cast<double>(intValue) << std::endl;
  } else if (isFloat) {
    std::cout << "char: ";
    if (std::isfinite(floatValue) &&
        std::isprint(static_cast<int>(floatValue))) {
      std::cout << "'" << static_cast<char>(floatValue) << "'";
    } else {
      std::cout << "Non displayable" << std::endl;
    }

    std::cout << "int: ";
    if (std::isfinite(floatValue) && floatValue >= INT_MIN &&
        floatValue <= static_cast<float>(INT_MAX)) {
      std::cout << static_cast<int>(floatValue);
    } else {
      std::cout << "impossible";
    }
    std::cout << std::endl;

    std::cout << "float: " << floatValue << "f" << std::endl;
    std::cout << "double: " << static_cast<double>(floatValue) << std::endl;
  } else if (isDouble) {
    std::cout << "char: ";
    if (std::isfinite(doubleValue) &&
        std::isprint(static_cast<int>(doubleValue))) {
      std::cout << "'" << static_cast<char>(doubleValue) << "'";
    } else {
      std::cout << "Non displayable";
    }
    std::cout << std::endl;

    std::cout << "int: ";
    if (std::isfinite(doubleValue) && doubleValue >= INT_MIN &&
        doubleValue <= static_cast<double>(INT_MAX)) {
      std::cout << static_cast<int>(doubleValue);
    } else {
      std::cout << "impossible";
    }
    std::cout << std::endl;

    std::cout << "float: " << static_cast<float>(doubleValue) << "f"
              << std::endl;
    std::cout << "double: " << doubleValue << std::endl;
  } else {
    std::cout << "Error: Invalid literal" << std::endl;
  }
}
