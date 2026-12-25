#ifndef __HYBRID_PROBLEM_H__
#define __HYBRID_PROBLEM_H__

#include "IGlobalOptimizationProblem.h"
#include "GKLSProblem.hpp"
#include "rosenbrock_function.h"
#include <vector>
#include <string>
#include <memory>

/**
 * \brief Для доступа к protected членам TGKLSProblem/IOptProblem
 * без изменения исходного кода сабмодуля GCGen.
 */
class GKLSAccessor : public TGKLSProblem
{
public:
    GKLSAccessor(int problemIndex, int dim, GKLSClass type, GKLSFuncionType functionType)
        : TGKLSProblem(problemIndex, dim, type, functionType) {}

    double Evaluate(int index, const std::vector<double>& y) const
    {
        return this->Compute(index, y);
    }

    const std::vector<double>& GetOptimumPoint() const
    {
        return this->mOptimumPoint;
    }

    double GetOptimumValue() const
    {
        return this->mOptimumValue;
    }
};

/**
 * \brief Гибридная задача: GKLS (многоэкстремальная часть) + Rosenbrock (одноэкстремальная часть).
 *
 * \details F(x) = F_gkls(x_1...x_k) + F_ros(x_{k+1}...x_n).
 * Первые GklsVariables координат отдаются генератору GKLS (многоэкстремальная часть),
 * остальные RosenbrockVariables координат — функции Розенброка (один локальный минимум).
 * Задача сепарабельна: её глобальный минимум равен сумме минимумов подзадач.
 *
 * Параметры задачи (через SetParameter или ключи командной строки):
 *   - GklsVariables       число переменных для GKLS (не меньше 2)
 *   - RosenbrockVariables число переменных для Розенброка (не меньше 1)
 */
class HybridProblem : public IGlobalOptimizationProblem
{
protected:
    /// Число переменных для GKLS (глобальная, многоэкстремальная часть)
    int mGklsDim;
    /// Число переменных для Розенброка (локальная, одноэкстремальная часть)
    int mRosDim;
    /// Размерность задачи
    int mDimension;

    /// Флаги
    bool mIsGklsDimSet;
    bool mIsRosDimSet;

    bool mIsInitialized;

    /// Подзадачи
    std::unique_ptr<GKLSAccessor> mGkls;
    std::unique_ptr<rosenbrock::RosenbrockFunction> mRos;

    /// Вспомогательный метод: устанавливает число переменных для обеих подзадач
    int SetVariables(int gklsCount, int rosCount);

public:
    HybridProblem();
    virtual ~HybridProblem();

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

    // --- Заглушки: дискретных переменных в этой задаче нет ---
    virtual int SetNumberOfDiscreteVariable(int) override { return IGlobalOptimizationProblem::PROBLEM_OK; }
    virtual int GetDiscreteVariableValues(std::vector<std::vector<std::string>>&) const override
    {
        return IGlobalOptimizationProblem::PROBLEM_OK;
    }

    using IGlobalOptimizationProblem::SetParameter;

    /**
     * \brief Устанавливает параметры задачи: GklsVariables, RosenbrockVariables.
     * \return PROBLEM_OK, PROBLEM_ERROR (недопустимое значение), PROBLEM_UNDEFINED (неизвестный параметр)
     */
    virtual int SetParameter(std::string name, std::string value) override;
    virtual int SetParameter(std::string name, IOptVariantType value) override;

    /**
     * \brief Возвращает список параметров и их текущие значения.
     */
    virtual void GetParameters(std::vector<std::string>& names, std::vector<std::string>& values) override;
};

extern "C" LIB_EXPORT_API IGlobalOptimizationProblem* create();
extern "C" LIB_EXPORT_API void destroy(IGlobalOptimizationProblem* ptr);

#endif // __HYBRID_PROBLEM_H__