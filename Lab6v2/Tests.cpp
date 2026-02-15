#include "Tests.hpp"

#include <iostream>
#include "MyEvaluator.hpp"
#include "GeneticAlgorithm.hpp"

void Tests::invalidLoadingTest()
{
	UniquePtr<MyEvaluator> evaluator;

	std::vector < std::string > fileNames{ "DoubleCapacity", "NegativeDemand", "NoEOF", "NoName", "StrCoord" };


	for (const std::string& fileName : fileNames) {
		auto loadResult = evaluator->loadProblemData("Vrp-Set-Broken", fileName, true);
		if (!loadResult.isSuccess())
		{
			std::cout << "Test of " <<fileName<< " :\n";
			for (const auto& err : loadResult.getErrorsRef())
			{
				std::cout << err->what() << "\n";
			}
		}
	}
}

void Tests::geneticAlgorithmTest()
{

	GABuildCtx ctx;
	ctx.evaluator = new MyEvaluator();

	auto loadResult = ctx.evaluator->loadProblemData("Vrp-Set-XML100", "XML100_2174_01", true);
	if (!loadResult.isSuccess())
	{
		std::cout << "Error during problem data loading:\n";
		for (const UniquePtr<Error>& error : loadResult.getErrorsRef())
		{
			std::cout << error->what() << "\n";
		}
	}

	ctx.popSize = 1000;
	ctx.tournamentSize = 3;
	ctx.crossProb = 0.7;
	ctx.mutationProb = 0.05;
	ctx.seed = 2137;
	auto gaResult = GeneticAlgorithm::createGeneticAlgorithm(ctx);

	if (!gaResult.isSuccess())
	{
		std::cout << "Error during Genetic Algorithm creation:\n";
		for (const UniquePtr<Error>& error : gaResult.getErrorsRef())
		{
			std::cout << error->what() << "\n";
		}
		return;
	}

	size_t iterations = 100;

	std::cout << "Algorithm started for: "<<iterations<<" iterations\n";

	auto gaPtr = gaResult.moveValPtr();
	for (size_t iteration = 0; iteration < iterations; iteration++)
	{
		gaPtr->runIteration();
		std::cout << "Iteration " << iteration << ", best fitness: " << gaPtr->getBestSolFit() << "\n";
	}

	std::cout << "Best fitnes: " << gaPtr->getBestSolFit() << "\n";
	std::cout << "Best solution: ";
	const std::vector<int>& bestSol = gaPtr->getBestSol();
	for (int gen : bestSol)
	{
		std::cout << gen << ", ";
	}
	std::cout << "\n";

}