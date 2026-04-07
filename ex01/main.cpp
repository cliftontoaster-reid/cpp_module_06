/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 11:23:44 by lfiorell          #+#    #+#             */
/*   Updated: 2026/04/07 15:20:48 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>

#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "Serializer.hpp"

static void printLine(const char* label, const std::string& value) {
  const int width = 20;
  int len = static_cast<int>(std::strlen(label));

  std::cout << "│ " << label;
  if (len < width) {
    std::cout << ' ';
    for (int i = 0; i < width - len - 1; ++i) std::cout << "┈";
  }
  std::cout << "┈┈─╊┉ " << value << std::endl;
}

static void printLine(const char* label, uintptr_t value) {
  std::ostringstream oss;
  oss << value;
  printLine(label, oss.str());
}

static void printLine(const char* label, const void* value) {
  std::ostringstream oss;
  oss << value;
  printLine(label, oss.str());
}

int main(void) {
  Data data;
  data.value = 42;

  uintptr_t raw = Serializer::serialize(&data);
  Data* restored = Serializer::deserialize(raw);

  std::cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━┓" << std::endl;
  std::cout << "┃ Serializer example     ┃" << std::endl;
  std::cout << "┞────────────────────────┨" << std::endl;
  printLine("Original address", &data);
  printLine("Original value", data.value);
  std::cout << "╞═╾──┈┈ ┈┈──╼════════════┫" << std::endl;
  printLine(" Raw value", raw);
  std::cout << "╞═╾──┈┈ ┈┈──╼════════════┫" << std::endl;
  printLine("Restored address", restored);
  printLine("Restored value", restored->value);
  std::cout << "└────────────────────────┚" << std::endl;

  return 0;
}
