// SerialSolver.hpp
// JAF 10/4/2025

#ifndef SERIALSOLVER_H
#define SERIALSOLVER_H

#include<functional>

#include "../Domain.hpp"
#include "../FractalBridge.hpp"

template<ITarget Target>
class SerialSolver: public IFracSolver<Target>
{
  private:
    // member data
    static int max_iters;
    constexpr static double escape_radius=2.0;
  public: 
    // constructors / destructors 
    SerialSolver()=default;
    virtual ~SerialSolver()=default;
    // member funcs
    virtual void SetMaxIters(int m); 
    virtual void WriteTarget(const Domain& d, Target& out) const;
};

// Statics ---------------------------------------
template<ITarget Target>
int SerialSolver<Target>::max_iters = 999;

#include "../../../source/Solvers/SerialSolver.cpp"

// // template instantiations ---------------------------------
// template class DynamicSolver<IntBuffer>;


#endif
