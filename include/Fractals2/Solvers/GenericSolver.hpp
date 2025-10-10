// GenericSolver.hpp
// JAF 10/7/2025

#ifndef GENERICSOLVER_H
#define GENERICSOLVER_H

#include<functional>

#include "../Domain.hpp"
#include "../FractalBridge.hpp"

template<ITarget Target>
class GenericSolver: public IFracSolver<Target>
{
  private:
    // member data
    static int max_iters;
    constexpr static double escape_radius=2.0;
    std::function<Complex_t(Complex_t, Complex_t)> m_fn; // iterates z = f(z,c) 
    std::function<std::tuple<Complex_t,Complex_t>(Complex_t)> m_init_fn; // initialize z,c = f(z,c) 
  public: 
    // constructors / destructors 
    GenericSolver(); // default constructor -> mandelbrot iteration functions
    virtual ~GenericSolver()=default;
    // member funcs
    virtual void SetMaxIters(int m); 
    virtual void WriteTarget(const Domain& d, Target& out) const;
    void SetIterFunc(std::function<Complex_t(Complex_t, Complex_t)> f);
    void SetInitFunc(std::function<std::tuple<Complex_t,Complex_t>(Complex_t)> f);
};

// Statics ---------------------------------------
template<ITarget Target>
int GenericSolver<Target>::max_iters = 999;

#include "../../../source/Solvers/GenericSolver.cpp"

// // template instantiations ---------------------------------
// template class DynamicSolver<IntBuffer>;


#endif