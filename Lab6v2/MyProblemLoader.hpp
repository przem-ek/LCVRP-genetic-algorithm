#pragma once
#include <functional>
#include "MyProblemData.hpp"
#include "UniquePtr.hpp"
#include "UniqueResult.hpp"

enum class FragmentType
{
	INT, DOUBLE, LINE, SECTION, END
};

class MyProblemLoader;

struct LcVrpFragment 
{
	std::string header;
	FragmentType type;

	std::function<UniqueResult<void, Error>(const std::string&, int&)> intParser;
	int* intTargetPtr;

	std::function<UniqueResult<void, Error>(const std::string&, double&)> doubleParser;
	double* doubleTragetPtr;

	std::function<UniqueResult<void, Error>(const std::string&, UniquePtr<DataBuildCtx>&)> lineParser;
	std::function<UniqueResult<void, Error>(std::ifstream& file, UniquePtr<DataBuildCtx>&)> sectionParser;
	bool used;

	static LcVrpFragment createIntParser(const std::string& header,
		std::function<UniqueResult<void, Error>(const std::string&, int&)> intParser, int* intTargetPtr);

	static LcVrpFragment createDoubleParser(const std::string& header,
		std::function<UniqueResult<void, Error>(const std::string&, double&)> doubleParser, double* doubleTargetPtr);

	static LcVrpFragment createLineParser(const std::string& header,
		std::function<UniqueResult<void, Error>(const std::string&, UniquePtr<DataBuildCtx>&)> lineParser);

	static LcVrpFragment createSectionParser(const std::string& header,
		std::function<UniqueResult<void, Error>(std::ifstream& file, UniquePtr<DataBuildCtx>&)> sectionParser);

	static LcVrpFragment createEOFParser(const std::string& header);
};

class MyProblemLoader 
{
public:

	MyProblemLoader(const std::string& folderName, const std::string& instanceName, bool useRandomPermutation);

	UniqueResult<MyProblemData, Error> loadProblem() const;

private:

	static constexpr unsigned int RANDOM_PERMUTATION_SEED = 42;

	std::string folderName_;
	std::string instanceName_;
	std::string filePath_;
	bool useRandomPermutation_;

	UniqueResult<DataBuildCtx, Error> parseLcVrpFile() const;
	std::unordered_map<std::string, LcVrpFragment> createFragmentParsers(UniquePtr<DataBuildCtx>& ctx) const;

	static UniqueResult<void, Error> parseIntLine(const std::string& line, int& buildCtxField);
	static UniqueResult<void, Error> parseDoubleLine(const std::string& line, double& buildCtxField);

	static UniqueResult<void, Error> parseNameLine(const std::string& line, UniquePtr<DataBuildCtx>& buildCtx);
	static UniqueResult<void, Error> parseEdgeWeightTypeLine(const std::string& line, UniquePtr<DataBuildCtx>& buildCtx);
	static UniqueResult<void, Error> parsePermutationLine(const std::string& line, UniquePtr<DataBuildCtx>& buildCtx);

	static UniqueResult<void, Error> parseEdgeWeightSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx);
	static UniqueResult<void, Error> parseNodeCoordSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx);
	static UniqueResult<void, Error> parseDemandSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx);
	static UniqueResult<void, Error> parseDepotSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx);
	
	std::vector<int> generateRandomPermutation(int numCustomers, int depotId) const;

};