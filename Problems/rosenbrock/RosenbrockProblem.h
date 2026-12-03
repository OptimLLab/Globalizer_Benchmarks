#ifndef __ROSENBROCK_PROBLEM_H__
#define __ROSENBROCK_PROBLEM_H__

#include "IGlobalOptimizationProblem.h"
#include "rosenbrock_function.h"
#include <vector>
#include <string>

/**
 * \brief Задача Розенброка.
 */
class RosenbrockProblem : public IGlobalOptimizationProblem
{
protected:
    rosenbrock::RosenbrockFunction mFunction;
    int mDimension;
    bool mIsInitialized;
    double mLeftBorder;
    double mRightBorder;

public:
    RosenbrockProblem();
    virtual ~RosenbrockProblem();

    virtual int Initialize() override;
    virtual int GetOptimumValue(double& value) const override;
    virtual int GetOptimumPoint(std::vector<double>& x, std::vector<std::string>& u) const override;
    virtual double CalculateFunctionals(const std::vector<double>& x, std::vector<std::string>& u, int fNumber) override;
    
    virtual int SetDimension(int dimension) override;
    virtual int GetDimension() const override;
    virtual void GetBounds(std::vector<double>& lower, std::vector<double>& upper) override;
    
    virtual int GetNumberOfFunctions() const override;
    virtual int GetNumberOfConstraints() const override;
    virtual int GetNumberOfCriterions() const override;
    virtual int GetNumberOfDiscreteVariable() const override;

    virtual int SetNumberOfDiscreteVariable(int) override { return IGlobalOptimizationProblem::PROBLEM_OK; }
    virtual int GetDiscreteVariableValues(std::vector<std::vector<std::string>>&) const override { return IGlobalOptimizationProblem::PROBLEM_OK; }
    virtual int SetParameter(std::string, std::string) override { return IGlobalOptimizationProblem::PROBLEM_UNDEFINED; }
    virtual int SetParameter(std::string, IOptVariantType) override { return IGlobalOptimizationProblem::PROBLEM_UNDEFINED; }
    virtual void GetParameters(std::vector<std::string>&, std::vector<std::string>&) override {}
};

extern "C" LIB_EXPORT_API IGlobalOptimizationProblem* create();
extern "C" LIB_EXPORT_API void destroy(IGlobalOptimizationProblem* ptr);

#endif // __ROSENBROCK_PROBLEM_H__