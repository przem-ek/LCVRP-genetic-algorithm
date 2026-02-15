#pragma once
#include <vector>
#include "Individual.hpp"

#include "MyEvaluator.hpp"
#include "UniqueResult.hpp"
#include "Error.hpp"
#include "GABuildCtx.hpp"

class GeneticAlgorithm
{
public:

	GeneticAlgorithm() = delete;

	static UniqueResult<GeneticAlgorithm, Error>createGeneticAlgorithm(GABuildCtx& ctx);

	//unique ptr doesn't have copy constructor, deep copy needed
	GeneticAlgorithm(const GeneticAlgorithm& other);

	GeneticAlgorithm(GeneticAlgorithm&& other) noexcept = default;

	void runIteration();

	const std::vector<int>& getBestSol() const { return bestSol_; };

	double getBestSolFit() const { return bestSolFit_; };

	GeneticAlgorithm& operator=(GeneticAlgorithm other) = delete;

	~GeneticAlgorithm() = default;

private:

	static UniqueResult<void, Error>validateGABuildCtx(const GABuildCtx& ctx);

	GeneticAlgorithm(const GABuildCtx& buildCtx);
	
	//must be unique, evaluation modifies evaluator state
	UniquePtr<MyEvaluator> evaluator_;

	size_t popSize_;
	size_t tournamentSize_;

	//previous population - used for selection, crossover and mutation
	std::vector<Individual> previousPopulation_;
	//current population
	std::vector<Individual> currentPopulation_;

	//probablilites
	const double crossProb_;
	const double mutationProb_;

	//random number generator
	std::mt19937 gen_;
	//distribution of probabilities [0.0, 1.0]
	std::uniform_real_distribution<double> probDist_;
	//distribution of gen [0, max gen]
	std::uniform_int_distribution<int> genMutationDist_;
	//distribution of crossover index [0, solution size - 1]
	std::uniform_int_distribution<unsigned int> crossIdxDist_;
	//distribution of population index [0, population size - 1]
	std::uniform_int_distribution<unsigned int> populationIdxDist_;

	std::vector<int> bestSol_;
	double bestSolFit_;

	//utils

	void evaluatePopulation(std::vector<Individual>& population);

	void mutatePopulation(std::vector<Individual>& population);

	const Individual& tournament(const std::vector<Individual>& population);


};