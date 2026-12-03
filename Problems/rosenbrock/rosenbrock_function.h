#ifndef __ROSENBROCK_FUNCTION_H__
#define __ROSENBROCK_FUNCTION_H__

#define MAX_ROSENBROCK_DIM 32

namespace rosenbrock {
  class RosenbrockFunction {
  private:
    unsigned int Rosenbrock_dim;

  public:
    RosenbrockFunction();
    ~RosenbrockFunction();

    unsigned int GetDimension() const;
    void SetDimension(unsigned int value);

    double Calculate(const double* y) const;
    void GetOptimumPoint(double* y) const;
    double GetOptimumValue() const;
    void GetBounds(double* lowerBound, double* upperBound) const;
  };
}
#endif