#define _USE_MATH_DEFINES
#include <math.h>
#include <cassert>
#include "rosenbrock_function.h"

using namespace rosenbrock;

RosenbrockFunction::RosenbrockFunction() {
  Rosenbrock_dim = 2;
}

RosenbrockFunction::~RosenbrockFunction() { }

void RosenbrockFunction::GetOptimumPoint(double *y) const {
  for (unsigned i = 0; i < Rosenbrock_dim; i++) {
    y[i] = 1.0;
  }
}

double RosenbrockFunction::GetOptimumValue() const {
  double *y = new double[Rosenbrock_dim];
  GetOptimumPoint(y);
  double val = Calculate(y);
  delete[] y;
  return val; 
}

void RosenbrockFunction::GetBounds(double* lowerBound, double* upperBound) const {
  for (unsigned i = 0; i < Rosenbrock_dim; i++) {
    lowerBound[i] = -30.0;
    upperBound[i] = 30.0;
  }
}

double RosenbrockFunction::Calculate(const double* y) const {
  double sum = 0, a = 0., b = 0.;
  for (int j = 0; j < (int)Rosenbrock_dim - 1; j++) {
    a = y[j] * y[j] - y[j + 1];
    b = 1.0 - y[j];
    sum += 100.0 * a * a + b * b;
  }
  return sum;
}

void RosenbrockFunction::SetDimension(unsigned int value) {
  assert(value >= 1 && value <= MAX_ROSENBROCK_DIM);
  Rosenbrock_dim = value;
}

unsigned int RosenbrockFunction::GetDimension() const {
  return Rosenbrock_dim;
}