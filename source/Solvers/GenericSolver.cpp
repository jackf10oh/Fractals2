// GenericSolver.cpp
// JAF 10/4/2024

#include "../../include/Fractals2/Solvers/GenericSolver.hpp"

// Constructors ----------------------------------------------
template<ITarget Target>
GenericSolver<Target>::GenericSolver()
{
  m_fn = [](Complex_t z, Complex_t c){return z*z + c;};
  m_init_fn = [](Complex_t z){return std::make_tuple(z,z); };
}

// Member Funcs --------------------------------------------
template<ITarget Target>
void GenericSolver<Target>::SetMaxIters(int m){
  if(m<1) throw std::runtime_error("bad max iterations.");
  max_iters = m; 
};

template<ITarget Target>
void GenericSolver<Target>::SetIterFunc(std::function<Complex_t(Complex_t, Complex_t)> f)
{ m_fn = f; };


template<ITarget Target>
void GenericSolver<Target>::SetInitFunc(std::function<std::tuple<Complex_t,Complex_t>(Complex_t)> f)
{ m_init_fn = f; };


template<ITarget Target>
void GenericSolver<Target>::WriteTarget(const Domain& d, Target& out) const
{
  out.Resize(d.rows, d.cols);
  for(std::size_t i=0; i<d.rows; i++){
    for(std::size_t j=0; j<d.cols; j++){
      Complex_t z = d.innerPoint(i,j);
      Complex_t c;;
      std::tie(z,c) = m_init_fn(z);
      int iters=0;
      while(std::abs(z)<=escape_radius && iters<max_iters){
        z = m_fn(z,c);
        iters++;
      }
      out.SetPixel(i,j,iters);
    }
  }
  // void return type 
};
