#pragma once
#include <limits>
#include <vector>
#include "MyProblemData.hpp"
#include "UniqueResult.hpp"
#include "UniquePtr.hpp"
#include "SharedPtr.hpp"

class MyEvaluator
{
public:

	static constexpr double WRONG_EVAL_VAL = std::numeric_limits<double>::max();

	MyEvaluator() = default;

	bool hasData() const;

	int getValidSolutionSize() const;

	int getNumGroups() const;

	double evalSolution(const std::vector<int>&solution) const;
	
	UniqueResult<void, Error> loadProblemData(const std::string& folderName, const std::string& instanceName, bool useRandomPermutation);

	~MyEvaluator() = default;

private:

	void buildRoutes(const std::vector<int>& solution) const;

	double evaluateRoute(const std::vector<int>& route) const;

	SharedPtr<MyProblemData> data_;

	mutable std::vector<std::vector<int>> routes_;

};