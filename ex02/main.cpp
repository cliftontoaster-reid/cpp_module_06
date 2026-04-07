/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 11:23:44 by lfiorell          #+#    #+#             */
/*   Updated: 2026/04/07 15:24:02 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>

#include "Base.hpp"

static void run(Base& base, int i) {
  Base* ptr = base.generate();
  if (!ptr) {
    throw std::runtime_error("Failed to generate object");
  }

  std::cout << "┏━━━━━━━━━━━━━━━━━━━━━━━━┓" << std::endl;
  std::cout << "┃ Iteration " << std::left << std::setw(13) << i << "┃"
            << std::endl;
  std::cout << "┞────────────────────────┨" << std::endl;
  std::cout << "│" << std::left << std::setw(23) << " Pointer" << " ╊┉ ";
  base.identify(ptr);
  std::cout << "│" << std::left << std::setw(23) << " Reference" << " ╊┉ ";
  base.identify(*ptr);
  std::cout << "└────────────────────────┚" << std::endl;

  delete ptr;
}

int main(void) {
  unsigned int seed = 0;
  std::ifstream random("/dev/random", std::ios::in | std::ios::binary);
  if (random.good()) {
    random.read(reinterpret_cast<char*>(&seed), sizeof(seed));
  }
  if (seed == 0) {
    seed = static_cast<unsigned int>(std::time(NULL));
  }
  std::srand(seed);

  Base base;
  for (int i = 0; i < 10; ++i) {
    try {
      run(base, i + 1);
    } catch (const std::exception& e) {
      std::cerr << "Error: " << e.what() << std::endl;
      return 1;
    }
  }
  return 0;
}
