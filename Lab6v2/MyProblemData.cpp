#include "MyProblemData.hpp"
#include <utility>

MyProblemData::MyProblemData(DataBuildCtx&& ctx) noexcept :
	name_(std::move(ctx.name)),
	dimension_(std::exchange(ctx.dimension, DataBuildCtx::INT_UNSET_VAL)),
	capacity_(std::exchange(ctx.capacity, DataBuildCtx::INT_UNSET_VAL)),
	distance_(std::exchange(ctx.distance, DataBuildCtx::DOUBLE_UNSET_VAL)),
	hasDistanceConstraint_(ctx.distance != DataBuildCtx::DOUBLE_UNSET_VAL),
	depot_(std::exchange(ctx.depot, DataBuildCtx::INT_UNSET_VAL)),
	numGroups_(std::exchange(ctx.numGroups, DataBuildCtx::INT_UNSET_VAL)),
	coordinates_(std::move(ctx.coordiantes)),
	demands_(std::move(ctx.demands)),
	permutation_(std::move(ctx.permutation)),
	edgeWeights_(std::move(ctx.edgeWeights))
{}

UniqueResult<void, Error> MyProblemData::failValidation(const std::string& msg)
{
	return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "dimension is invalid"));
}

UniqueResult<void, Error> MyProblemData::validateBuildContext(const DataBuildCtx& ctx)
{
	if (ctx.dimension == DataBuildCtx::INT_UNSET_VAL)
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "dimension is not set"));
	else if (ctx.dimension <= 0) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "dimension is invalid"));

	if (ctx.capacity == DataBuildCtx::INT_UNSET_VAL) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "capacity is not set"));
	else 
		if (ctx.capacity <= 0) 
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "capacity is invalid"));

	if (ctx.depot == DataBuildCtx::INT_UNSET_VAL) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "depot is not set"));
	else 
		if (ctx.depot <= 0) 
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "depot is invalid"));

	if (ctx.numGroups == DataBuildCtx::INT_UNSET_VAL) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "numGroups is not set"));
	else 
		if (ctx.numGroups <= 0) 
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "numGroups is invalid"));

	if (ctx.name.empty()) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "name is not set or empty"));

	if (ctx.distance != DataBuildCtx::DOUBLE_UNSET_VAL && ctx.distance <= 0) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "distance is invalid"));

	if (ctx.edgeWeightType == EdgeWeightType::UNSET) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "edge weight type is not set"));

	if (ctx.edgeWeightType == EdgeWeightType::EUC2D && ctx.coordiantes.empty()) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "coordinates is not set"));

	if (ctx.demands.empty()) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "demands is not set"));

	if (ctx.permutation.empty()) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "permutation is empty"));

	if (ctx.demands.size() != ctx.dimension) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "size of demands is invalid"));

	if (ctx.edgeWeightType == EdgeWeightType::EUC2D && ctx.coordiantes.size() != ctx.dimension) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "coordinates are empty, or invalid size for EUC_2D"));

	if (ctx.edgeWeightType == EdgeWeightType::EXPLICIT && !ctx.coordiantes.empty())
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "non empty coordiantes for EXPLICIT - internal error"));

	for (int demand : ctx.demands)
	{
		if (demand < 0) 
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "value in demands is invalid"));
	}

	if (ctx.permutation.size() != (ctx.dimension - 1)) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "invalid permutation size"));

	std::vector<bool> permutationCheck(ctx.dimension, false);

	for (int permutationVal : ctx.permutation)
	{
		permutationCheck[permutationVal - 1] = true;
	}

	int differentIndexesInPermutation = 0;

	for (bool check : permutationCheck)
	{
		differentIndexesInPermutation += check;
	}

	if (differentIndexesInPermutation != (ctx.dimension - 1)) 
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "invlaid permutatoin, nodes repeated"));

	std::size_t dimM = ctx.edgeWeights->getDimM();
	std::size_t dimN = ctx.edgeWeights->getDimN();

	if (dimM < 0 || dimN < 0)  
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "edge weight dimensions are invalid"));

	for (std::size_t m = 0; m < dimM; m++)
	{
		for (std::size_t n = 0; n < dimN; n++)
		{
			if ((*ctx.edgeWeights)[m][n] < 0.0) 
				return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "invalid weight in edge weight matrix"));
		}
	}

	if (ctx.distance != DataBuildCtx::DOUBLE_UNSET_VAL)
	{
		int m = ctx.depot - 1;

		for (int n = 0; n < dimN; n++)
		{
			if ((*ctx.edgeWeights)[m][n] > ctx.distance) 
				return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION, "not all nodes are reachable from the depot"));
		}
	}

	return UniqueResult<void, Error>::Ok();
}

UniqueResult<MyProblemData, Error> MyProblemData::createMyProblemData(DataBuildCtx& ctx)
{
	auto validationResult = validateBuildContext(ctx);
	if (validationResult.isSuccess()) return UniqueResult<MyProblemData, Error>::Ok(new MyProblemData(std::move(ctx)));
	else return UniqueResult<MyProblemData, Error>::Fail(validationResult.moveErrors());
}

MyProblemData::MyProblemData(const MyProblemData& other) :
	name_(other.name_),
	dimension_(other.dimension_),
	capacity_(other.capacity_),
	distance_(other.distance_),
	hasDistanceConstraint_(other.hasDistanceConstraint_),
	depot_(other.depot_),
	numGroups_(other.numGroups_),
	coordinates_(other.coordinates_),
	demands_(other.demands_),
	permutation_(other.permutation_),
	edgeWeights_(new Matrix<double>(*other.edgeWeights_))
{ }

MyProblemData::MyProblemData(MyProblemData&& other) noexcept:
	name_(std::move(other.name_)),
	dimension_(std::exchange(other.dimension_, DataBuildCtx::INT_UNSET_VAL)),
	capacity_(std::exchange(other.capacity_, DataBuildCtx::INT_UNSET_VAL)),
	distance_(std::exchange(other.distance_, DataBuildCtx::DOUBLE_UNSET_VAL)),
	hasDistanceConstraint_(std::exchange(other.hasDistanceConstraint_, false)),
	depot_(std::exchange(other.depot_, DataBuildCtx::INT_UNSET_VAL)),
	numGroups_(std::exchange(other.numGroups_, DataBuildCtx::INT_UNSET_VAL)),
	coordinates_(std::move(other.coordinates_)),
	demands_(std::move(other.demands_)),
	permutation_(std::move(other.permutation_)),
	edgeWeights_(std::exchange(other.edgeWeights_, nullptr))
{}

MyProblemData& MyProblemData::operator=(MyProblemData other)
{
	std::swap(name_, other.name_);
	std::swap(dimension_, other.dimension_);
	std::swap(capacity_, other.capacity_);
	std::swap(distance_, other.distance_);
	std::swap(hasDistanceConstraint_, other.hasDistanceConstraint_);
	std::swap(depot_, other.depot_);
	std::swap(numGroups_, other.numGroups_);
	std::swap(coordinates_, other.coordinates_);
	std::swap(demands_, other.demands_);
	std::swap(permutation_, other.permutation_);
	std::swap(edgeWeights_, other.edgeWeights_);

	return *this;
}