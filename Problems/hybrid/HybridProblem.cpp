#include "HybridProblem.h"
#include <algorithm>
#include <stdexcept>
#include <cstdlib>

// ------------------------------------------------------------------------------------------------
HybridProblem::HybridProblem()
    : mGklsDim(2),
    mRosDim(2),
    mDimension(4),
    mIsGklsDimSet(false),
    mIsRosDimSet(false),
    mIsInitialized(false),
    mGkls(nullptr),
    mRos(nullptr)
{
}

// ------------------------------------------------------------------------------------------------
HybridProblem::~HybridProblem() = default;

// ------------------------------------------------------------------------------------------------
int HybridProblem::SetVariables(int gklsCount, int rosCount)
{
    // GKLS требует размерность минимум 2
    if (gklsCount < 2)
        return IGlobalOptimizationProblem::PROBLEM_ERROR;
    // Функция Розенброка требует размерность минимум 1
    if (rosCount < 1)
        return IGlobalOptimizationProblem::PROBLEM_ERROR;

    mGklsDim = gklsCount;
    mRosDim = rosCount;
    mDimension = mGklsDim + mRosDim;

    if (mIsInitialized)
        return Initialize();

    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::Initialize()
{
    mGkls = std::make_unique<GKLSAccessor>(1, mGklsDim, Simple, TD);

    mRos = std::make_unique<rosenbrock::RosenbrockFunction>();
    mRos->SetDimension(static_cast<unsigned int>(mRosDim));

    mIsInitialized = true;
    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::GetOptimumValue(double& value) const
{
    if (!mIsInitialized) return IGlobalOptimizationProblem::PROBLEM_UNDEFINED;

    // Поскольку функция сепарабельна: F(x, y) = F_gkls(x) + F_ros(y),
    // глобальный минимум равен сумме минимумов отдельных подзадач.
    double valRos = mRos->GetOptimumValue(); // Для Розенброка это всегда 0.0
    double valGkls = mGkls->GetOptimumValue();

    value = valGkls + valRos;
    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::GetOptimumPoint(std::vector<double>& x, std::vector<std::string>& u) const
{
    if (!mIsInitialized) return IGlobalOptimizationProblem::PROBLEM_UNDEFINED;

    x.resize(mDimension);
    u.clear(); // В этой задаче нет дискретных переменных

    const std::vector<double>& gklsOpt = mGkls->GetOptimumPoint();
    for (int i = 0; i < mGklsDim; ++i) {
        x[i] = gklsOpt[i];
    }

    std::vector<double> rosOpt(mRosDim);
    mRos->GetOptimumPoint(rosOpt.data());
    for (int i = 0; i < mRosDim; ++i) {
        x[mGklsDim + i] = rosOpt[i];
    }

    return IGlobalOptimizationProblem::PROBLEM_OK;
}

// ------------------------------------------------------------------------------------------------
double HybridProblem::CalculateFunctionals(const std::vector<double>& x, std::vector<std::string>& u, int fNumber)
{
    if (!mIsInitialized) return 1E+100; // GKLS_MAX_VALUE
    if (fNumber != 0) return 1E+100;    // У нас только 1 критерий (fNumber == 0)

    // Разделяем входной вектор полной размерности на две части
    std::vector<double> xGkls(x.begin(), x.begin() + mGklsDim);
    std::vector<double> xRos(x.begin() + mGklsDim, x.end());

    // Вычисляем значения на подзадачах независимо
    double valGkls = mGkls->Evaluate(0, xGkls);
    double valRos = mRos->Calculate(xRos.data());

    return valGkls + valRos;
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::SetDimension(int dimension)
{
    if (dimension == mDimension)
        return IGlobalOptimizationProblem::PROBLEM_OK;

    if (mIsGklsDimSet && mIsRosDimSet)
        return IGlobalOptimizationProblem::PROBLEM_ERROR;

    if (mIsRosDimSet)
    {
        int newGkls = dimension - mRosDim;
        return SetVariables(newGkls, mRosDim);
    }
    else if (mIsGklsDimSet)
    {
        int newRos = dimension - mGklsDim;
        return SetVariables(mGklsDim, newRos);
    }
    else
    {
        int newGkls = std::max(2, dimension / 2);
        int newRos = dimension - newGkls;
        if (newRos < 1) {
            newGkls = 2;
            newRos = dimension - 2;
        }
        return SetVariables(newGkls, newRos);
    }
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::GetDimension() const
{
    return mDimension;
}

// ------------------------------------------------------------------------------------------------
void HybridProblem::GetBounds(std::vector<double>& lower, std::vector<double>& upper)
{
    if (!mIsInitialized) return;

    lower.resize(mDimension);
    upper.resize(mDimension);

    // Границы для глобальных переменных (GKLS): [-1.0, 1.0]
    for (int i = 0; i < mGklsDim; ++i) {
        lower[i] = -1.0;
        upper[i] = 1.0;
    }
    // Границы для локальных переменных (Rosenbrock): [-30.0, 30.0]
    for (int i = 0; i < mRosDim; ++i) {
        lower[mGklsDim + i] = -30.0;
        upper[mGklsDim + i] = 30.0;
    }
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::GetNumberOfFunctions() const { return 1; }
int HybridProblem::GetNumberOfConstraints() const { return 0; }
int HybridProblem::GetNumberOfCriterions() const { return 1; }
int HybridProblem::GetNumberOfDiscreteVariable() const { return 0; }

// ------------------------------------------------------------------------------------------------
int HybridProblem::SetParameter(std::string name, std::string value)
{
    if (name != "GklsVariables" && name != "RosenbrockVariables")
        return IGlobalOptimizationProblem::PROBLEM_UNDEFINED;

    int v = 0;
    try
    {
        size_t pos = 0;
        v = std::stoi(value, &pos);
        // Проверяем, что в строке не было мусора после числа
        if (value.find_first_not_of(" \t", pos) != std::string::npos)
            return IGlobalOptimizationProblem::PROBLEM_ERROR;
    }
    catch (const std::exception&)
    {
        return IGlobalOptimizationProblem::PROBLEM_ERROR;
    }

    int res = IGlobalOptimizationProblem::PROBLEM_OK;
    if (name == "GklsVariables")
    {
        res = SetVariables(v, mRosDim);
        if (res == IGlobalOptimizationProblem::PROBLEM_OK)
            mIsGklsDimSet = true;
    }
    else if (name == "RosenbrockVariables")
    {
        res = SetVariables(mGklsDim, v);
        if (res == IGlobalOptimizationProblem::PROBLEM_OK)
            mIsRosDimSet = true;
    }
    return res;
}

// ------------------------------------------------------------------------------------------------
int HybridProblem::SetParameter(std::string name, IOptVariantType value)
{
    if (std::holds_alternative<int>(value))
        return SetParameter(name, std::to_string(std::get<int>(value)));
    if (std::holds_alternative<std::string>(value))
        return SetParameter(name, std::get<std::string>(value));
    return IGlobalOptimizationProblem::PROBLEM_ERROR;
}

// ------------------------------------------------------------------------------------------------
void HybridProblem::GetParameters(std::vector<std::string>& names, std::vector<std::string>& values)
{
    names = { "GklsVariables", "RosenbrockVariables" };
    values = { std::to_string(mGklsDim), std::to_string(mRosDim) };
}

// ------------------------------------------------------------------------------------------------
extern "C" LIB_EXPORT_API IGlobalOptimizationProblem* create()
{
    return new HybridProblem();
}

// ------------------------------------------------------------------------------------------------
extern "C" LIB_EXPORT_API void destroy(IGlobalOptimizationProblem* ptr)
{
    delete ptr;
}