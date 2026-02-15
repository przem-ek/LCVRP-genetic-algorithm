#pragma once
#include <vector>
#include "MyEvaluator.hpp"
#include<random>
#include<limits>
#include <unordered_map>

class Individual
{
public:

	static constexpr double DEFAULT_FITNESS = std::numeric_limits<double>::max();

	Individual() = delete;
	
	Individual(std::size_t size, std::uniform_int_distribution<int>& genDist, std::mt19937& gen);
	Individual(const std::vector<int>& genotype);
	Individual(std::vector<int>&& genotype) noexcept;
	
	double evaluate(MyEvaluator& evaluator);

	void cross(const Individual& other, std::size_t crossIdx, Individual& child1, Individual& child2) const;

	void mutate(double mutationProb, std::uniform_int_distribution<int>& genMutationDist, std::uniform_real_distribution<double>& probDist, std::mt19937& gen);
	
	double getFitness() const;

	const std::vector<int>& getGenotype() const;

private:

	bool evaluated_;

	std::vector<int> genotype_;
	
	double fitness_;

};