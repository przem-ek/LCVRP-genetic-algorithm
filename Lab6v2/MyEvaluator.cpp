#include "MyEvaluator.hpp"
#include "MyProblemLoader.hpp"

double MyEvaluator::evalSolution(const std::vector<int>& solution) const

{
	if (!data_) return WRONG_EVAL_VAL;

	buildRoutes(solution);

	double routesCost = 0.0;

	for (const std::vector<int>& route : routes_)
	{
		routesCost += evaluateRoute(route);
	}

	return routesCost;

}

void MyEvaluator::buildRoutes(const std::vector<int>& solution) const
{
	//each group is represented by a sequence of nodes

	for (std::vector<int>& route: routes_)
	{
		route.clear();
	}

	const std::vector<int>& permutation = data_->getPermutation();

	//creating routes
	for (size_t i = 0; i < permutation.size(); i++) {
		int customerId = permutation[i];
		// customer id start from 2 (depot is 1), so customer index = customer_id - 2
		int customerIndex = customerId - 2;

		int group = solution[customerIndex];
		routes_[group].push_back(customerId);
	}
}

double  MyEvaluator::evaluateRoute(const std::vector<int>& route) const
{
	int currentLoad = 0;

	double currentDistance = 0;

	double totalCost = 0;

	int depotIndex = data_->getDepot() - 1;

	int lastPosIndex = depotIndex;

	const Matrix<double>& edgeWeights = data_->getEdgeWeights();

	const std::vector<int>& demands = data_->getDemands();

	int maxCapacity = data_->getCapacity();

	bool hasDistanceConst = data_->hasDistaceConstraint();

	double maxDistance = data_->getDistance();

	for (std::size_t i = 0; i < route.size(); i++)
	{
		int customerId = route[i];
		int customerIndex = customerId - 1;
		int customerDemand = demands[customerIndex];

		// we check if adding this new customer would exceed capacity
		if (currentLoad + customerDemand > maxCapacity)
		{
			double distToDepot = edgeWeights[lastPosIndex][depotIndex];

			currentDistance += distToDepot;
			totalCost += currentDistance;

			// reset for new subtour
			currentLoad = 0;
			currentDistance = 0.0;
			lastPosIndex = depotIndex;
		}

		double distToCustomer = edgeWeights[lastPosIndex][customerIndex];

		if (hasDistanceConst)
		{
			double distBackToDepot = edgeWeights[customerIndex][depotIndex];

			// would this customer + return to depot exceed max_distance?
			if (currentDistance + distToCustomer + distBackToDepot > maxDistance)
			{
				// close current subtour and start new one
				double distToDepot = edgeWeights[lastPosIndex][depotIndex];

				currentDistance += distToDepot;
				totalCost += currentDistance;

				// reset for new subtour starting from depot
				currentLoad = 0;
				currentDistance = 0.0;
				lastPosIndex = depotIndex;

				// recalculate distance to customer from depot
				distToCustomer = edgeWeights[lastPosIndex][customerIndex];
			}
		}

		currentDistance += distToCustomer;
		currentLoad += customerDemand;
		lastPosIndex = customerIndex;

	}

	currentDistance += edgeWeights[lastPosIndex][depotIndex];
	totalCost += currentDistance;

	return totalCost;
}

bool MyEvaluator::hasData() const
{
	return static_cast<bool>(data_);
}

UniqueResult<void, Error> MyEvaluator::loadProblemData(const std::string& folderName, const std::string& instanceName, bool useRandomPermutation)
{
	MyProblemLoader loader(folderName, instanceName, useRandomPermutation);

	UniqueResult<MyProblemData, Error> loadResult = loader.loadProblem();

	if(loadResult.isSuccess())
	{
		data_ = loadResult.moveValPtr();
		//seting up vector of possible routes
		routes_.resize(data_->getNumGroups());
		
		for(std::vector<int>& route: routes_)
		{
			route.reserve(data_->getNumCustomers());
		}
		return UniqueResult<void, Error>::Ok();
	}
	else
	{
		return UniqueResult<void, Error>::Fail(loadResult.moveErrors());
	}
}

int MyEvaluator::getValidSolutionSize() const
{
	return data_->getDimension() - 1;
}

int MyEvaluator::getNumGroups() const
{
	return data_->getNumGroups();
}