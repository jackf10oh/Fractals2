// FixedFractal.hpp
// JAF 10/4/2025

#ifndef FIXEDFRAC_H
#define FIXEDFRAC_H

#include<memory>

#include "Domain.hpp"
#include "FractalBridge.hpp"

template<ITarget Target> 
class FixedFractal: public IFractal<Target>
{
  private:
    // member data 
    Domain m_domain; 
    Target m_target;
    std::shared_ptr<IFracSolver<Target>> m_solver; // nice to have copy constructor
  public:
    // constructors 
    // without domain 
    FixedFractal(std::shared_ptr<IFracSolver<Target>> solver) : m_solver(solver), m_domain(0,0)
      {m_target.Resize(0,0);};
    // with domain
    FixedFractal(std::shared_ptr<IFracSolver<Target>> solver, Domain d) 
      : m_solver(solver), m_domain(d)
      {m_target.Resize(d.rows, d.cols);};
    // destructors
    virtual ~FixedFractal()=default;
    // member funcs
    virtual void SetDomain(const Domain& d){ m_domain=d; };
    virtual Domain GetDomain() const { return m_domain; };
    virtual void SetSolver(std::shared_ptr<IFracSolver<Target>> s){ m_solver=s; };

    virtual Target& GetTarget(){ 
      m_solver->WriteTarget(m_domain, m_target);
      return m_target;
    };
    virtual Target GetTargetClone(){ 
      m_solver->WriteTarget(m_domain, m_target);
      return m_target;
    };
};

#endif