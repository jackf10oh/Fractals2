// DynamicSolver.cpp
// JAF 10/4/2025

#include "../../include/Solvers/DynamicSolver.hpp"
#include<iostream>

// Statics --------------------------------------------------
template<ITarget Target>
int DynamicSolver<Target>::max_iters = 999;

template<ITarget Target>
std::size_t DynamicSolver<Target>::pix_threshold = 50;

// Utility Functions --------------------------------
std::tuple<Domain, Domain> horizontal_divide(const Domain& d){
  if(d.cols<=1) throw std::runtime_error("bad domain divide");

  std::size_t col_offset = d.cols / 2;

  // Left Domain
  Domain d01{.rows=d.rows, 
             .cols=col_offset, 
             .topLeft=d.topLeft, 
             .bottomRight=d.innerPoint(d.rows-1,col_offset-1)};
  // Right Domain
  Domain d02{.rows=d.rows,  
             .cols=d.cols-col_offset,
             .topLeft=d.innerPoint(0,col_offset),  
             .bottomRight=d.bottomRight};
  // returns tuple
  return {d01,d02};
};

std::tuple<Domain, Domain> vertical_divide(const Domain& d){
  if(d.rows<=1) throw std::runtime_error("bad domain divide");

  std::size_t row_offset = d.rows / 2;

  // Top DOmain
  Domain d01{.rows=row_offset, 
             .cols=d.cols, 
             .topLeft=d.topLeft, 
             .bottomRight=d.innerPoint(row_offset-1,d.cols-1)};
  // Bottom Domain
  Domain d02{.rows=d.rows-row_offset,  
             .cols=d.cols,
             .topLeft=d.innerPoint(row_offset,0),  
             .bottomRight=d.bottomRight};
  // returns tuple
  return {d01,d02};
};

// Member Functions --------------------------------------
template<ITarget Target>
int DynamicSolver<Target>::escape_time(Complex_t z) const{
  Complex_t c = z;
  int iter = 0;
  while(std::abs(z)<=escape_radius && iter<max_iters){
    z = z*z + c;
    iter++;
  }
  return iter;
};

template<ITarget Target>
bool DynamicSolver<Target>::common_escape(const Domain& d) const{
  // common iters we hope for on each pixel of boundary
  int iters = escape_time(d.topLeft);

  // check top and bottom boundary have same escape
  for(std::size_t j=0; j<d.cols; j++){
    auto topPoint = d.innerPoint(0,j);
    auto bottomPoint = d.innerPoint(d.rows-1, j);
    if(escape_time(topPoint)!=iters) return false;
    if(escape_time(bottomPoint)!=iters) return false;
  }
  // check left and right boundary have same escape
  for(std::size_t i=0; i<d.rows; i++){
    auto leftPoint = d.innerPoint(i, 0);
    auto rightPoint = d.innerPoint(i, d.cols-1);
    if(escape_time(leftPoint)!=iters) return false;
    if(escape_time(rightPoint)!=iters) return false;
  }
  // all 4 boundaries mathced the common escape time
  return true;
};

template<ITarget Target>
void DynamicSolver<Target>::serial_write_target(const Domain& d, Target& out, std::size_t row_offset, std::size_t col_offset) const
{
  for(std::size_t i=0; i<d.rows; i++){
    for(std::size_t j=0; j<d.cols; j++){
      Complex_t z = d.innerPoint(i,j);
      int iters=escape_time(z);
      out.SetPixel(i+row_offset,j+col_offset,iters);
    };
  };
  // void return type 
};

template<ITarget Target>
void DynamicSolver<Target>::dynamic_write_target_horizontal(const Domain& d, Target& out, std::size_t row_offset, std::size_t col_offset) const
{
  // std::cout << "Call to dynamic_write(). Horizontal" << std::endl;
  // std::cout << "Domain: " << d.rows << ", " << d.cols << std::endl; 

  // check boundaries for equal escape time
  if(common_escape(d))
  {
    // fill all of Target with common value
    int iters = escape_time(d.topLeft); 
    for(std::size_t i=0; i<d.rows; i++){
      for(std::size_t j=0; j<d.cols; j++){
        out.SetPixel(i+row_offset, j+col_offset, iters);
      }
    }
    return;
  }

  // boundaries are uneven. check pixel dimension thresholds
  
  // if there are enough rows. split horizontally
  if(d.cols>pix_threshold)
  {
    auto [d01, d02] = horizontal_divide(d);
    // the next split will be vertical
    #pragma omp task shared(out)
    dynamic_write_target_vertical(d01,out, row_offset, col_offset);
    #pragma omp task shared(out)
    dynamic_write_target_vertical(d02,out, row_offset, col_offset+d01.cols);
  }
  else
  {
    // there might possibly still be enough cols for vertical split
    if(d.rows>pix_threshold)
    {
      auto [d01, d02] = vertical_divide(d);
      // the next split will be horizontal
      #pragma omp task shared(out)
      dynamic_write_target_horizontal(d01,out, row_offset,col_offset);
      #pragma omp task shared(out)
      dynamic_write_target_horizontal(d02,out, row_offset+d01.rows,col_offset);
    }
    else // if neither. compute serially.
    {
      serial_write_target(d, out, row_offset, col_offset);
    }  
  }
};

template<ITarget Target>
void DynamicSolver<Target>::dynamic_write_target_vertical(const Domain& d, Target& out, std::size_t row_offset, std::size_t col_offset) const
{
  // std::cout << "Call to dynamic_write(). Vertical" << std::endl;
  // std::cout << "Domain: " << d.rows << ", " << d.cols << std::endl; 

  // check boundaries for equal escape time
  if(common_escape(d))
  {
    // fill all of Target with common value
    int iters = escape_time(d.topLeft); 
    for(std::size_t i=0; i<d.rows; i++){
      for(std::size_t j=0; j<d.cols; j++){
        out.SetPixel(i+row_offset, j+col_offset, iters);
      }
    }
    return;
  }

  // boundaries are uneven. check pixel dimension thresholds

  // if there are enough cols. split vertically
  if(d.rows>pix_threshold)
  {
    auto [d01, d02] = vertical_divide(d);
    // the next split will be vertical
    #pragma omp task shared(out)
    dynamic_write_target_horizontal(d01,out, row_offset, col_offset);
    #pragma omp task shared(out)
    dynamic_write_target_horizontal(d02,out, row_offset+d01.rows, col_offset);
    return;
  }
  else
  {
    // there might possibly still be enough cols for vertical split
    if(d.cols>pix_threshold)
    {
      auto [d01, d02] = horizontal_divide(d);
      // the next split will be horizontal
      #pragma omp task shared(out)
      dynamic_write_target_vertical(d01,out, row_offset,col_offset);
      #pragma omp task shared(out)
      dynamic_write_target_vertical(d02,out, row_offset,col_offset+d01.cols);
      return;
    }
    else // if neither. compute serially.
    {
      serial_write_target(d, out, row_offset, col_offset);
      return;
    }  
  }
};

template<ITarget Target>
void DynamicSolver<Target>::WriteTarget(const Domain& d, Target& out) const{
  out.Resize(d.rows,d.cols);
  #pragma omp parallel
  {
    #pragma omp single
    {
      dynamic_write_target_horizontal(d, out, 0, 0);
    }
  } // openmp will wait until all tasks have finished.
}

// template instantiations ---------------------------------
template class DynamicSolver<IntBuffer>;

