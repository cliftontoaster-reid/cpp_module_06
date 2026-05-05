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

  SpecialLiteral(const char* s, float f);
  SpecialLiteral(const char* s, double d);
  ~SpecialLiteral();

  // Getter
  bool getIsFloat() const;
  float getFloatValue() const;
  double getDoubleValue() const;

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
  ScalarConverter();
  ScalarConverter(const ScalarConverter&);
  ScalarConverter& operator=(const ScalarConverter&);
  ~ScalarConverter();

 public:
  static void convert(const std::string& literal);
};
