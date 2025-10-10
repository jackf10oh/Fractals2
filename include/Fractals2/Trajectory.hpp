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
  
  inline int max_iters = 30;
  inline double escape_radius = 2.0;
  inline std::function<Complex_t(Complex_t, Complex_t)> fn = [](Complex_t z, Complex_t c){ return z*z + c;};
  inline std::function<std::tuple<Complex_t,Complex_t>(Complex_t,Complex_t)> init_fn = [](Complex_t z, Complex_t c){return std::make_tuple(z,c);};
  inline Traj_t Calc(Complex_t z){
    Traj_t result;
    result.reserve(max_iters);
    int iters=0;
    Complex_t c=z;
    std::tie(z,c) = init_fn(z,c);
    do 
    {
      result.push_back(z);
      z = fn(z,c);
      iters++;
    }
    while(std::abs(z)<=escape_radius && iters<max_iters);

    return result;
  }
  inline Traj_t Calc(Complex_t z, Complex_t c){
    Traj_t result;
    result.reserve(max_iters);
    std::tie(z,c) = init_fn(z,c);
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