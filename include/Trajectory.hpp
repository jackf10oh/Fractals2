// Trajectory.hpp
// JAF 10/5/2025

#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include<complex>
#include<vector>
#include<functional>

using Complex_t = std::complex<double>;

namespace Traj
{

  using Traj_t = std::vector<Complex_t>;
  
  int max_iters = 30;
  double escape_radius = 2.0;
  std::function<Complex_t(Complex_t, Complex_t)> fn = [](Complex_t z, Complex_t c){ return z*z + c;};
  Traj_t Calc(Complex_t z){
    Traj_t result;
    result.reserve(max_iters);
    int iters=0;
    Complex_t c=z;
    do 
    {
      result.push_back(z);
      z = fn(z,c);
      iters++;
    }
    while(std::abs(z)<=escape_radius && iters<max_iters);

    return result;
  }
  Traj_t Calc(Complex_t z, Complex_t c){
    Traj_t result;
    result.reserve(30);
    int iters=0;
    do
    {
      result.push_back(z);
      z = fn(z,c);
      iters++;
    }
    while(std::abs(z)<escape_radius && iters<max_iters);
    return result;
  }
};

#endif