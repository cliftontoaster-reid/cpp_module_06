/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 11:27:34 by lfiorell          #+#    #+#             */
/*   Updated: 2026/04/07 11:35:06 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

class A;
class B;
class C;

class Base {
 public:
  virtual ~Base();
  Base* generate(void);
  void identify(Base* p);
  void identify(Base& p);
};