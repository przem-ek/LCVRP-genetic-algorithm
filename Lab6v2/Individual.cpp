#include "Individual.hpp"
Individual::Individual(const std::vector<int>& genotype) :
	genotype_(genotype),
	fitness_(DEFAULT_FITNESS),
	evaluated_(false)
{}

Individual::Individual(std::vector<int>&& genotype) noexcept:
	genotype_(std::move(genotype)),
	fitness_(DEFAULT_FITNESS),
	evaluated_(false)
{}

Individual::Individual(std::size_t size, std::uniform_int_distribution<int>& genDist, std::mt19937& gen):
	fitness_(DEFAULT_FITNESS),
	evaluated_(false)
{
	genotype_.reserve(size);
	for(std::size_t i = 0; i < size; i++)
	{
		genotype_.emplace_back(genDist(gen));
	}
}

double Individual::evaluate(MyEvaluator& evaluator)
{
	if (!evaluated_) 
	{ 
		fitness_ = evaluator.evalSolution(genotype_); 
	}
	evaluated_ = true;
	return fitness_;
}

void Individual::mutate(double mutationProb, std::uniform_int_distribution<int>& genMutationDist, std::uniform_real_distribution<double>& probDist, std::mt19937& gen)
{
	for(std::size_t i = 0; i < genotype_.size(); i++)
	{
		if (probDist(gen) <= mutationProb) {
			int newGen = genMutationDist(gen);
			if(genotype_[i] != newGen) 
				evaluated_ = false;
			genotype_[i] = newGen;
		}
	}
}

void Individual::cross(const Individual& other, std::size_t crossIdx, Individual& child1, Individual& child2) const 
{
	const std::vector<int>& firstParentGenotype = genotype_;
	const std::vector<int>& secondParentGenotype = other.genotype_;

	for (std::size_t i = 0; i <= crossIdx; i++)
	{
		child1.genotype_[i] = (firstParentGenotype[i]);
		child2.genotype_[i] = (secondParentGenotype[i]);
	}

	for (std::size_t i = crossIdx; i < firstParentGenotype.size(); i++)
	{
		child1.genotype_[i] = (secondParentGenotype[i]);
		child2.genotype_[i] = (firstParentGenotype[i]);
	}

	//new genotypes have to be evalutad
	child1.evaluated_ = false;
	child2.evaluated_ = false;

	return;
}

double Individual::getFitness() const
{
	return fitness_;
}

const std::vector<int>& Individual::getGenotype() const
{
	return genotype_;
}