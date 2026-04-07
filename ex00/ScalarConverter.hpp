/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 11:21:08 by lfiorell          #+#    #+#             */
/*   Updated: 2026/04/07 11:21:08 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <string>

class SpecialLiteral {
 public:
  const char* str;

  SpecialLiteral(const char* s, float f)
      : str(s), isFloat(true), floatValue(f) {}
  SpecialLiteral(const char* s, double d)
      : str(s), isFloat(false), doubleValue(d) {}
  ~SpecialLiteral() {}

  // Getter
  bool getIsFloat() const { return isFloat; }
  float getFloatValue() const {
    if (!isFloat) {
      return static_cast<float>(doubleValue);
    }
    return floatValue;
  }
  double getDoubleValue() const {
    if (isFloat) {
      return static_cast<double>(floatValue);
    }
    return doubleValue;
  }

 private:
  bool isFloat;
  union {
    float floatValue;
    double doubleValue;
  };
};

class ScalarConverter {
 private:
  // Private constructor + deleted copy ops → class cannot be instantiated
  ScalarConverter() {}
  ScalarConverter(const ScalarConverter&) {}
  ScalarConverter& operator=(const ScalarConverter&) { return *this; }
  ~ScalarConverter() {}

 public:
  static void convert(const std::string& literal);
};
