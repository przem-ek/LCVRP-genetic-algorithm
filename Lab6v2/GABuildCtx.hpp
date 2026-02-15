#pragma once
#include "UniquePtr.hpp"
#include "MyEvaluator.hpp"

struct GABuildCtx
{
	UniquePtr<MyEvaluator> evaluator;
	int popSize;
	
	int tournamentSize;
	
	double crossProb;
	double mutationProb;
	int seed;

};