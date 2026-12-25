#include "RosenbrockProblem.h"
#include <algorithm>

// ------------------------------------------------------------------------------------------------
RosenbrockProblem::RosenbrockProblem()
{
    mDimension = 2;
    mIsInitialized = false;
    mLeftBorder = -30.0;
    mRightBorder = 30.0;
}

// ------------------------------------------------------------------------------------------------
RosenbrockProblem::~RosenbrockProblem() = default;

// ------------------------------------------------------------------------------------------------
int RosenbrockProblem::Initialize()
{
    if (mIsInitialized) return IGlobalOptimizationProblem::PROBLEM_OK;
    
    mFunction.SetDimension(mDimension);
    mIsInitialized = true;
    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
int RosenbrockProblem::GetOptimumValue(double& value) const
{
    if (!mIsInitialized) return IGlobalOptimizationProblem::PROBLEM_UNDEFINED;
    value = mFunction.GetOptimumValue(); // Всегда 0.0
    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
int RosenbrockProblem::GetOptimumPoint(std::vector<double>& x, std::vector<std::string>& u) const
{
    if (!mIsInitialized) return IGlobalOptimizationProblem::PROBLEM_UNDEFINED;
    
    x.resize(mDimension);
    mFunction.GetOptimumPoint(x.data()); // Заполняет все элементы значением 1.0
    u.clear(); // Дискретных переменных нет
    
    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
double RosenbrockProblem::CalculateFunctionals(const std::vector<double>& x, std::vector<std::string>& u, int fNumber)
{
    if (!mIsInitialized) return 1E+100;
    if (fNumber != 0) return 1E+100; // У нас только 1 критерий (fNumber == 0)
    
    return mFunction.Calculate(x.data());
}

// ------------------------------------------------------------------------------------------------
int RosenbrockProblem::SetDimension(int dimension)
{
    if (dimension < 1 || dimension > MAX_ROSENBROCK_DIM) {
        return IGlobalOptimizationProblem::PROBLEM_ERROR;
    }
    mDimension = dimension;
    if (mIsInitialized) {
        return Initialize();
    }
    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
int RosenbrockProblem::GetDimension() const
{
    return mDimension;
}

// ------------------------------------------------------------------------------------------------
void RosenbrockProblem::GetBounds(std::vector<double>& lower, std::vector<double>& upper)
{
    if (!mIsInitialized) return;
    
    lower.assign(mDimension, mLeftBorder);
    upper.assign(mDimension, mRightBorder);
}

// ------------------------------------------------------------------------------------------------
int RosenbrockProblem::GetNumberOfFunctions() const { return 1; }
int RosenbrockProblem::GetNumberOfConstraints() const { return 0; }
int RosenbrockProblem::GetNumberOfCriterions() const { return 1; }
int RosenbrockProblem::GetNumberOfDiscreteVariable() const { return 0; }

// ------------------------------------------------------------------------------------------------
extern "C" LIB_EXPORT_API IGlobalOptimizationProblem* create()
{
    return new RosenbrockProblem();
}

extern "C" LIB_EXPORT_API void destroy(IGlobalOptimizationProblem* ptr)
{
    delete ptr;
}