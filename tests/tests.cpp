// test_example.cpp
// JAF 10/6/2025

#include<vector>
#include<memory>
#include<gtest/gtest.h>
#include<gmock/gmock.h>

#include "../include/Fractals2/Domain.hpp"
#include "../include/Fractals2/FixedFractal.hpp"
#include "../include/Fractals2/Solvers/SerialSolver.hpp"
#include "../include/Fractals2/Solvers/NaiveSolver.hpp"
#include "../include/Fractals2/Solvers/DynamicSolver.hpp"
#include "../include/Fractals2/Solvers/GenericSolver.hpp"
#include "../include/Fractals2/Trajectory.hpp"

// ComplexDomain Suite ---------------------------------
TEST(ComplexDomain, IsBraceInitConstructible){
  // init with rows, cols, point 1, point 2
  Domain d = {.rows=99, .cols=99, .topLeft={-1.0,1.0}, .bottomRight={1.0,-1.0}};
};

TEST(ComplexDomain, CalculateInnerPoints){
  std::complex<double> corner1(-1.0,1.0), corner2(1.0,-1.0);
  Domain d = {.rows=9, .cols=9, .topLeft=corner1, .bottomRight=corner2};
  auto p1 = d.innerPoint(0,0);
  auto p2 = d.innerPoint(d.rows/2, d.cols/2);
  auto p3 = d.innerPoint(d.rows-1,d.cols-1);

  ASSERT_THAT(p1,testing::Eq(d.topLeft));
  ASSERT_THAT(p2,testing::Eq(std::complex<double>(0,0)));
  ASSERT_THAT(p3,testing::Eq(d.bottomRight));
};

// FixedAndSerial Suite ---------------------------------------- 
TEST(FixedAndSerial, FixedFracConstructible){
  // simply make a fixed fractal and do nothing with it
  auto my_solver = std::make_shared<SerialSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(my_solver);
};

TEST(FixedAndSerial, FixedFracGetSetDomain){
  // make a fixed frac with serial solver
  auto my_solver = std::make_shared<SerialSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(my_solver);

  // make a complex domain  
  std::complex<double> corner1(-1.0,1.0), corner2(1.0,-1.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();
};

TEST(FixedAndSerial, SerialSolverGetTarget){
  // make a fixed frac with serial solver
  auto my_solver = std::make_shared<SerialSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(my_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(2.0,-2.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer result = my_frac.GetTarget();
}; 

// Solvers Suite ---------------------------------------
TEST(Solvers, NaiveSolveWriteToTarget){
  // make a fixed frac with naive solver
  auto naive_solver = std::make_shared<NaiveSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(naive_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,20), corner2(2.0,-2.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer result = my_frac.GetTarget();
}; 

TEST(Solvers, NaiveEqToSerial){
  // make a fixed frac with serial solver
  auto serial_solver = std::make_shared<SerialSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(serial_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(2.0,-2.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer serial_result = my_frac.GetTarget();

  // change to new solver
  auto naive_solver = std::make_shared<NaiveSolver<IntBuffer>>();
  my_frac.SetSolver(naive_solver);

  // get new result
  IntBuffer naive_result = my_frac.GetTarget();

  // assert results are equal
  ASSERT_THAT(naive_result.m_data, testing::Eq(serial_result.m_data));
}; 

TEST(Solvers, DynamicSolveWriteToTarget){
  // make a fixed frac with serial solver
  auto dynamic_solver = std::make_shared<DynamicSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(dynamic_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(1.99,-1.99);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer result = my_frac.GetTarget();
}; 

TEST(Solvers, DynamicEqToSerial){
  // make a fixed frac with serial solver
  auto serial_solver = std::make_shared<SerialSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(serial_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(1.99,-1.99);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer serial_result = my_frac.GetTarget();

  // change to new solver
  auto dynamic_solver = std::make_shared<DynamicSolver<IntBuffer>>();
  my_frac.SetSolver(dynamic_solver);

  // get new result
  IntBuffer dynamic_result = my_frac.GetTarget();

  // assert results are equal
  ASSERT_THAT(dynamic_result.m_data, testing::Eq(serial_result.m_data));
}; 

TEST(Solvers, GenericSolveWriteToTarget){
  // make a fixed frac with serial solver
  auto generic_solver = std::make_shared<GenericSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(generic_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(2.0,-2.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer result = my_frac.GetTarget();
}; 

TEST(Solvers, GenericEqToSerial){
  // make a fixed frac with serial solver
  auto serial_solver = std::make_shared<SerialSolver<IntBuffer>>();
  FixedFractal<IntBuffer> my_frac(serial_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(2.0,-2.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer serial_result = my_frac.GetTarget();

  // change to new solver
  auto generic_solver = std::make_shared<GenericSolver<IntBuffer>>();
  my_frac.SetSolver(generic_solver);

  // get new result
  IntBuffer dynamic_result = my_frac.GetTarget();

  // assert results are equal
  ASSERT_THAT(dynamic_result.m_data, testing::Eq(serial_result.m_data));
}; 

TEST(Solvers, GenericSetFuncs){
  // make a fixed frac with serial solver
  auto generic_solver = std::make_shared<GenericSolver<IntBuffer>>();
  generic_solver->SetInitFunc([](Complex_t z){ return std::tuple(z, Complex_t(-0.5125, 0.5213));});
  generic_solver->SetIterFunc([](Complex_t z, Complex_t c){return z*z+c;}); 
  FixedFractal<IntBuffer> my_frac(generic_solver);

  // make a complex domain  
  std::complex<double> corner1(-2.0,2.0), corner2(2.0,-2.0);
  Domain d = {.rows=20, .cols=20, .topLeft=corner1, .bottomRight=corner2};

  // Set domain of fractal. and retrieve it
  my_frac.SetDomain(d);
  Domain d_copy = my_frac.GetDomain();

  // get the IntBuffer target back from FixedFrac
  IntBuffer result = my_frac.GetTarget();
}

TEST(Solvers, SerialSetMaxIters){
  // make a solver and set the max iters allowed
  auto my_solver = std::make_shared<SerialSolver<IntBuffer>>();
  my_solver->SetMaxIters(999);
}

TEST(Solvers, DynamicSetMaxIters){
  // make a solver and set the max iters allowed
  auto my_solver = std::make_shared<DynamicSolver<IntBuffer>>();
  my_solver->SetMaxIters(999);
}

TEST(Solvers, NaiveSetMaxIters){
  // make a solver and set the max iters allowed
  auto my_solver = std::make_shared<NaiveSolver<IntBuffer>>();
  my_solver->SetMaxIters(999);
}

TEST(Solvers, GenericSetMaxIters){
  // make a solver and set the max iters allowed
  auto my_solver = std::make_shared<GenericSolver<IntBuffer>>();
  my_solver->SetMaxIters(999);
}
// Trajectory Suite ---------------------------------

TEST(Trajectories, TrajectoryIsConstructible){
  // construct a trajectory and do nothing
  Traj::Traj_t my_traj;
}

TEST(Trajectories, TrajectoryOuterPoint){
  // complex point z outside escape radius 
  Complex_t z = Complex_t(-2.0,2.0);

  // my_traj should contain only 1 point z
  Traj::Traj_t my_traj = Traj::Calc(z);

  // check assertions
  ASSERT_THAT(my_traj.size(), testing::Eq(1));
  ASSERT_THAT(my_traj[0], testing::Eq(z));
}

TEST(Trajectories, TrajectoryInnerPoint){
  // complex point z outside escape radius 
  Complex_t z = Complex_t(0.0, 0.0);

  // my_traj should contain only 1 point
  Traj::Traj_t my_traj = Traj::Calc(z);

  // inner point should make a trajectory with max_iters elements
  ASSERT_THAT(my_traj.size(), testing::Eq( Traj::max_iters ));
}

// Run Tests ---------------------------------------

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}