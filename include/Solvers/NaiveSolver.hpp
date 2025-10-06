// NaiveSolver.hpp
// JAF 10/5/2025

#ifndef NAIVESOLVER_H
#define NAIVESOLVER_H

#include<functional>

#include "../Domain.hpp"
#include "../FractalBridge.hpp"

template<ITarget Target>
class NaiveSolver: public IFracSolver<Target>
{
  private:
    // member data
    static int max_iters;
    constexpr static double escape_radius=2.0;
  public: 
    // constructors / destructors 
    NaiveSolver()=default;
    virtual ~NaiveSolver()=default;
    // member funcs
    virtual void WriteTarget(const Domain& d, Target& out) const;
};

#endif
