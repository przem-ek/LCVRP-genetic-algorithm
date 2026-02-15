#pragma once

#include <string>
#include <vector>
#include "DataBuildUtils.hpp"
#include "UniqueResult.hpp"
#include "UniquePtr.hpp"
#include "Error.hpp"
#include "Matrix.hpp"

class MyProblemData
{
public:

	MyProblemData() = delete;

	//unique ptr doesn't have copy constructor, deep copy of data is needed
	MyProblemData(const MyProblemData& other);

	//set fields of moving object to to default values 
	MyProblemData(MyProblemData&& other) noexcept;

	const std::string& getName() const { return name_; }
	int getDimension() const { return dimension_; }
	int getCapacity() const { return capacity_; }
	double getDistance() const { return distance_; }
	bool hasDistaceConstraint() const { return hasDistanceConstraint_; }
	int getDepot() const { return depot_; }
	int getNumCustomers() const { return dimension_ - 1;}
	int getNumGroups() const { return numGroups_; }

	const std::vector<Coordinate>& getCoordinates() const { return coordinates_; }
	const std::vector<int>& getDemands() const { return demands_; }
	const std::vector<int>& getPermutation() const { return permutation_; }
	const Matrix<double>& getEdgeWeights() const { return *edgeWeights_; }

	static UniqueResult<MyProblemData, Error> createMyProblemData(DataBuildCtx& ctx);

	MyProblemData& operator=(MyProblemData other);

	~MyProblemData() = default;

private:

	MyProblemData(DataBuildCtx&& context) noexcept;

	static UniqueResult<void, Error> validateBuildContext(const DataBuildCtx& ctx);
	static UniqueResult<void, Error> failValidation(const std::string& msg);

	std::string name_;
	int dimension_; 
	int capacity_;
	double distance_; 
	bool hasDistanceConstraint_;
	int depot_; 
	int numGroups_;

	std::vector<Coordinate> coordinates_; 
	std::vector<int> demands_; 
	std::vector<int> permutation_; 

	UniquePtr<Matrix<double>> edgeWeights_;

};