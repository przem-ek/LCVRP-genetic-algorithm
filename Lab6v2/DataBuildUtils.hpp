#pragma once
#include "Matrix.hpp"
#include "UniquePtr.hpp"

struct Coordinate
{
	double x;
	double y;

	Coordinate() : x(0.0), y(0.0) {}
	Coordinate(double x, double y) : x(x), y(y) {}
};

enum class EdgeWeightType
{
	UNSET,
	EXPLICIT,
	EUC2D
};

struct DataBuildCtx
{
	static constexpr double DOUBLE_UNSET_VAL = -1;
	static constexpr int INT_UNSET_VAL = -1;

	std::string name;
	int dimension;
	int capacity;
	double distance;
	int depot;
	int numGroups;

	EdgeWeightType edgeWeightType;

	std::vector<Coordinate> coordiantes;
	std::vector<int> demands;
	std::vector<int> permutation;
	UniquePtr<Matrix<double>> edgeWeights;

	DataBuildCtx() :
		name(""),
		dimension(INT_UNSET_VAL),
		capacity(INT_UNSET_VAL),
		distance(DOUBLE_UNSET_VAL),
		depot(INT_UNSET_VAL),
		numGroups(INT_UNSET_VAL),
		edgeWeights(nullptr),
		edgeWeightType(EdgeWeightType::UNSET)
	{ }

	~DataBuildCtx() = default;
};
