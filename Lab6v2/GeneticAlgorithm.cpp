#include "GeneticAlgorithm.hpp"
#include<limits>
#include <iostream>
#include <functional>

GeneticAlgorithm::GeneticAlgorithm(const GABuildCtx& buildCtx) :
	evaluator_(new MyEvaluator(*buildCtx.evaluator)),
	popSize_(buildCtx.popSize),
	gen_(buildCtx.seed),
	probDist_(0,1),
	genMutationDist_(0,buildCtx.evaluator->getNumGroups()-1),
	crossIdxDist_(0, buildCtx.evaluator->getValidSolutionSize() -1),
	populationIdxDist_(0, buildCtx.popSize - 1),
	bestSolFit_(std::numeric_limits<double>::max()),
	tournamentSize_(buildCtx.tournamentSize),
	crossProb_(buildCtx.crossProb),
	mutationProb_(buildCtx.mutationProb)
{
	//initialization of population
	previousPopulation_.reserve(buildCtx.popSize);
	currentPopulation_.reserve(buildCtx.popSize);
	for(size_t i = 0; i < popSize_; i++)
	{
		previousPopulation_.emplace_back(evaluator_->getValidSolutionSize(), genMutationDist_, gen_);
	}
	currentPopulation_ = previousPopulation_;

	//evaluation of first population - initialization of best solution and best fitness
	evaluatePopulation(currentPopulation_);
	
}

GeneticAlgorithm::GeneticAlgorithm(const GeneticAlgorithm& other) :
	evaluator_(new MyEvaluator(*other.evaluator_)),
	popSize_(other.popSize_),
	gen_(other.gen_),
	probDist_(other.probDist_),
	genMutationDist_(other.genMutationDist_),
	crossIdxDist_(other.crossIdxDist_),
	populationIdxDist_(other.populationIdxDist_),
	tournamentSize_(other.tournamentSize_),
	crossProb_(other.crossProb_),
	mutationProb_(other.mutationProb_),
	previousPopulation_(other.previousPopulation_),
	currentPopulation_(other.currentPopulation_),
	bestSol_(other.bestSol_),
	bestSolFit_(other.bestSolFit_)
{ }

UniqueResult<void, Error> GeneticAlgorithm::validateGABuildCtx(const GABuildCtx& ctx)
{

	if(!ctx.evaluator)
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION,
			"Evaluator cannot be a nullptr"));

	if(!ctx.evaluator->hasData())
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION,
			"Evaluator cannot be passed without a data"));

	if(ctx.crossProb < 0 || ctx.crossProb > 1)
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION,
			"Invalid cross porobablity"));

	if (ctx.mutationProb < 0 || ctx.mutationProb > 1)
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION,
			"Invalid mutation porobablity"));

	if (ctx.popSize < 1)
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION,
			"Invalid population size"));

	if (ctx.tournamentSize < 1)
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::VALIDATION,
			"Invalid tournament size"));

	return UniqueResult<void, Error>::Ok();

}

UniqueResult<GeneticAlgorithm, Error> GeneticAlgorithm::createGeneticAlgorithm(GABuildCtx& ctx)
{
	auto GACtxValidationResult = validateGABuildCtx(ctx);

	if (!GACtxValidationResult.isSuccess()) 
		return UniqueResult<GeneticAlgorithm, Error>::Fail(GACtxValidationResult.moveErrors());
	else
		return UniqueResult<GeneticAlgorithm, Error>::Ok(new GeneticAlgorithm(ctx));

}

void GeneticAlgorithm::runIteration()
{
	//current population is now used as a previous
	std::swap(previousPopulation_, currentPopulation_);

	//create new population
	size_t newPopSize = 0;

	while(newPopSize < popSize_)
	{
		const Individual& parent1 = tournament(previousPopulation_);
		if(newPopSize + 1 >= popSize_)
		{
			//population is full copy one individual
			currentPopulation_[newPopSize++] = parent1;
		}
		else 
		{
			bool foundAnotherParent = false;
			while(!foundAnotherParent)
			{
				const Individual& parent2 = tournament(previousPopulation_);
				
				if (&parent2 != &parent1)
				{
					foundAnotherParent = true;
				
					//indidvudals to be replaced 
					Individual& child1 = currentPopulation_[newPopSize++];
					Individual& child2 = currentPopulation_[newPopSize++];

					if (probDist_(gen_) < crossProb_)
					{
						//crossover
						size_t crossIdx = crossIdxDist_(gen_);
						parent1.cross(parent2, crossIdx, child1, child2);
					}
					else
					{
						//copy 
						child1 = parent1;
						child2 = parent2;
					}
				}
			}		
		}
	}

	//mutation
	mutatePopulation(currentPopulation_);

	//eavluation and best solution update
	evaluatePopulation(currentPopulation_);

}

void GeneticAlgorithm::evaluatePopulation(std::vector<Individual>& population)
{
	for (Individual& ind : population)
	{
		ind.evaluate(*evaluator_);
		//check wheter this fitness is the best one
		if (ind.getFitness() < bestSolFit_)
		{
			bestSolFit_ = ind.getFitness();
			bestSol_ = ind.getGenotype();
		}
	}
}

const Individual& GeneticAlgorithm::tournament(const std::vector<Individual>& population)
{
	std::vector<std::size_t> usedIndexes;
	usedIndexes.reserve(tournamentSize_);

	std::size_t idx = populationIdxDist_(gen_);
	std::size_t bestIdx = idx;
	usedIndexes.push_back(idx);

	while (usedIndexes.size() != tournamentSize_)
	{
		idx = populationIdxDist_(gen_);
		bool isNew = true;

		for (std::size_t usedIdx : usedIndexes)
		{
			if (usedIdx == idx) 
			{
				isNew = false;
				break;
			}
		}

		if (isNew)
		{
			usedIndexes.push_back(idx);
			if (population[idx].getFitness() < population[bestIdx].getFitness())
			{
				bestIdx = idx;
			}
		}

	}

	return population[bestIdx];
}

void GeneticAlgorithm::mutatePopulation(std::vector<Individual>& population)
{
	for (Individual& ind : population)
	{
		ind.mutate(mutationProb_, genMutationDist_, probDist_, gen_);
	}
}