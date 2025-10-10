// Domain.hpp 
// JAF 10/4/2025

#ifndef DOMAIN_H
#define DOMAIN_H

#include<complex>

using Complex_t = std::complex<double>;

struct Domain
{
  std::size_t rows;
  std::size_t cols;
  Complex_t topLeft;
  Complex_t bottomRight;
  Complex_t innerPoint(std::size_t i, std::size_t j) const 
  {
    double x_offset = (j*(bottomRight.real()-topLeft.real())) / (cols-1);
    double y_offset = (i*(bottomRight.imag()-topLeft.imag())) / (rows-1);
    return topLeft + Complex_t(x_offset,y_offset);
  }
};

#endif