// DynamicSolver.hpp
// JAF 10/4/2025 

#include "../Domain.hpp"
#include "../FractalBridge.hpp"

template<ITarget Target>
class DynamicSolver: public IFracSolver<Target>
{
  private:
    // member data
    static int max_iters;
    constexpr static double escape_radius=2.0;
    static std::size_t pix_threshold; // domains with less rows/cols will be calculated serially
  public:
    // constructors / destructors
    DynamicSolver()=default;
    virtual ~DynamicSolver()=default;
    // member funcs
    int escape_time(Complex_t z) const;
    bool common_escape(const Domain& d) const; 
    void serial_write_target(const Domain& d, Target& out, std::size_t row_offset, std::size_t col_offset) const;
    void dynamic_write_target_horizontal(const Domain& d, Target& out, std::size_t row_offset, std::size_t col_offset) const;
    void dynamic_write_target_vertical(const Domain& d, Target& out, std::size_t row_offset, std::size_t col_offset) const;
    virtual void WriteTarget(const Domain& d, Target& out) const;
};


