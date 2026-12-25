#ifdef GKLS_MCO_LIBRARY
#include <gtest/gtest.h>
#include "GlobalOptimizationProblemManager.h"

namespace
{
constexpr int ok = IGlobalOptimizationProblem::PROBLEM_OK;
constexpr int invalidParameter = IGlobalOptimizationProblem::PROBLEM_ERROR;

class GklsMco : public ::testing::Test
{
protected:
  void SetUp() override
  {
    ASSERT_EQ(0, manager.LoadProblemLibrary(GKLS_MCO_LIBRARY));
    problem = manager.GetProblem();
    ASSERT_NE(nullptr, problem);
  }

  GlobalOptimizationProblemManager manager;
  IGlobalOptimizationProblem* problem = nullptr;
  std::vector<std::string> discrete;
};

TEST_F(GklsMco, ReportsDomainAndRejectsInvalidIndices)
{
  EXPECT_EQ(2, problem->GetDimension());
  EXPECT_EQ(ok, problem->SetDimension(2));
  EXPECT_EQ(invalidParameter, problem->SetDimension(3));
  std::vector<double> lower, upper;
  problem->GetBounds(lower, upper);
  EXPECT_EQ((std::vector<double>{-1.0, -1.0}), lower);
  EXPECT_EQ((std::vector<double>{1.0, 1.0}), upper);
  EXPECT_EQ(2, problem->GetNumberOfConstraints());
  EXPECT_EQ(2, problem->GetNumberOfCriterions());
  EXPECT_EQ(4, problem->GetNumberOfFunctions());

  for (const std::string index : {"0", "101", "2x"})
    EXPECT_EQ(invalidParameter, problem->SetParameter("problemIndex", index));
  std::vector<std::string> names, values;
  problem->GetParameters(names, values);
  EXPECT_EQ((std::vector<std::string>{"problemIndex"}), names);
  EXPECT_EQ((std::vector<std::string>{"1"}), values);
}

TEST_F(GklsMco, DistinguishesConstraintsAtOppositeCorners)
{
  ASSERT_EQ(ok, problem->SetParameter("problemIndex", std::string("100")));
  ASSERT_EQ(ok, problem->Initialize());

  // На задаче №100 в каждом из этих углов нарушено ровно одно ограничение.
  const std::vector<double> topLeft{-1.0, 1.0}, bottomRight{1.0, -1.0};
  EXPECT_NEAR(-0.076155125455937583, problem->CalculateFunctionals(topLeft, discrete, 0), 1e-11);
  EXPECT_NEAR(0.28410889859103361, problem->CalculateFunctionals(topLeft, discrete, 1), 1e-11);
  EXPECT_NEAR(0.096439400618368032, problem->CalculateFunctionals(bottomRight, discrete, 0), 1e-11);
  EXPECT_NEAR(-0.12923789226131993, problem->CalculateFunctionals(bottomRight, discrete, 1), 1e-11);
}

TEST_F(GklsMco, WrapsSecondCriterionAfterInstance100)
{
  const std::vector<double> x{0.25, -0.5};
  ASSERT_EQ(ok, problem->Initialize());
  const double firstCriterion = problem->CalculateFunctionals(x, discrete, 2);

  ASSERT_EQ(ok, problem->SetParameter("problemIndex", IOptVariantType{100}));
  ASSERT_EQ(ok, problem->Initialize());
  EXPECT_NE(firstCriterion, problem->CalculateFunctionals(x, discrete, 2));
  EXPECT_DOUBLE_EQ(firstCriterion, problem->CalculateFunctionals(x, discrete, 3));
}
}
#endif
