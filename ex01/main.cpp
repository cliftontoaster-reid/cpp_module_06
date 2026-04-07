/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 11:23:44 by lfiorell          #+#    #+#             */
/*   Updated: 2026/04/07 15:07:45 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdint.h>

#include <iomanip>
#include <iostream>

#include "Serializer.hpp"

int main(void) {
  Data data;
  data.value = 42;

  uintptr_t raw = Serializer::serialize(&data);
  Data* restored = Serializer::deserialize(raw);

  std::cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━┓" << std::endl;
  std::cout << "┃ Serializer example     ┃" << std::endl;
  std::cout << "┞────────────────────────┨" << std::endl;
  std::cout << "│ " << std::left << std::setw(22) << "Original address"
            << " ╊┉ " << &data << std::endl;
  std::cout << "│ " << std::left << std::setw(22) << "Original value" << " ╊┉ "
            << data.value << std::endl;
  std::cout << "╞═╕         ╒════════════┫" << std::endl;
  std::cout << "│ " << std::left << std::setw(22) << " Raw value" << " ╊┉ "
            << raw << std::endl;
  std::cout << "╞═╛         ╘════════════┫" << std::endl;
  std::cout << "│ " << std::left << std::setw(22) << "Restored address"
            << " ╊┉ " << restored << std::endl;
  std::cout << "│ " << std::left << std::setw(22) << "Restored value" << " ╊┉ "
            << restored->value << std::endl;
  std::cout << "└────────────────────────┚" << std::endl;

  return 0;
}
