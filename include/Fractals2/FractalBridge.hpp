// FractalBridge.hpp
// JAF 10/4/2025

#ifndef FRACTALBRIDGE_H
#define FRACTALBRIDGE_H 

#include<vector>

#include "Domain.hpp"

template<typename T>
concept ITarget = requires(T c, std::size_t i, std::size_t j, int iters, 
                          std::size_t rows, std::size_t cols)
{ c.Resize(rows,cols); c.SetPixel(i,j, iters); };

struct IntBuffer
{
  std::vector<std::vector<int>> m_data;
  void Resize(std::size_t rows, std::size_t cols){
    m_data = std::vector<std::vector<int>>(rows, std::vector<int>(cols, 0));
  };
  void SetPixel(std::size_t i, std::size_t j, int iters){
    m_data[i][j]=iters;
  };
};

template<ITarget Target>
class IFracSolver
{
  public:
    // constructors / destructors 
    virtual ~IFracSolver()=default;
    // member funcs
    virtual void SetMaxIters(int m)=0;
    virtual void WriteTarget(const Domain& d, Target& out) const=0;
};

template<ITarget Target>
class IFractal
{
  public:
    // constructors / destructors 
    virtual ~IFractal()=default;
    // member funcs
    virtual void SetDomain(const Domain& d)=0;
    virtual Domain GetDomain() const=0;
    virtual Target& GetTarget()=0; // nonconst. implementation will possibly use Fractal's state
};

#endif
