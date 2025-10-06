// SerialSolver.cpp
// JAF 10/4/2024

#include "../../include/FractalBridge.hpp"
#include "../../include/Solvers/SerialSolver.hpp"

// Statics ---------------------------------------
template<ITarget Target>
int SerialSolver<Target>::max_iters = 999;

// Member Funcs --------------------------------------------
template<ITarget Target>
void SerialSolver<Target>::WriteTarget(const Domain& d, Target& out) const
{
  out.Resize(d.rows, d.cols);
  for(std::size_t i=0; i<d.rows; i++){
    for(std::size_t j=0; j<d.cols; j++){
      Complex_t z = d.innerPoint(i,j);
      Complex_t c = d.innerPoint(i,j);
      int iters=0;
      while(std::abs(z)<=escape_radius && iters<max_iters){
        z = z*z + c;
        iters++;
      }
      out.SetPixel(i,j,iters);
    }
  }
  // void return type 
};

// template instantiations -----------------------------------------------
template class SerialSolver<IntBuffer>;