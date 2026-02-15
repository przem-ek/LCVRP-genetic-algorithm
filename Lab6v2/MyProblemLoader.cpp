#include "MyProblemLoader.hpp"
#include "UniquePtr.hpp"

#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <random>

LcVrpFragment LcVrpFragment::createIntParser(const std::string& header,
	std::function<UniqueResult<void, Error>(const std::string&, int&)> intParser, int* intTargetPtr)
{
	return LcVrpFragment{ header, FragmentType::INT, intParser, intTargetPtr, nullptr, nullptr, nullptr, nullptr, false };
}

LcVrpFragment LcVrpFragment::createDoubleParser(const std::string& header,
	std::function<UniqueResult<void, Error>(const std::string&, double&)> doubleParser, double* doubleTargetPtr)
{
	return LcVrpFragment{ header, FragmentType::DOUBLE, nullptr, nullptr, doubleParser, doubleTargetPtr, nullptr, nullptr, false };
}

LcVrpFragment LcVrpFragment::createLineParser(const std::string& header,
	std::function<UniqueResult<void, Error>(const std::string&, UniquePtr<DataBuildCtx>&)> lineParser)
{
	return LcVrpFragment{ header, FragmentType::LINE, nullptr, nullptr, nullptr, nullptr, lineParser, nullptr, false };
}

LcVrpFragment LcVrpFragment::createSectionParser(const std::string& header,
	std::function<UniqueResult<void, Error>(std::ifstream& file, UniquePtr<DataBuildCtx>&)> sectionParser)
{
	return LcVrpFragment{ header, FragmentType::SECTION, nullptr, nullptr, nullptr, nullptr, nullptr, sectionParser, false };
}

LcVrpFragment LcVrpFragment::createEOFParser(const std::string& header)
{
	return LcVrpFragment{ header, FragmentType::END, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, false };
}




MyProblemLoader::MyProblemLoader(const std::string& folderName, const std::string& instanceName, bool useRandomPermutation) :
	folderName_(folderName),
	instanceName_(instanceName),
	useRandomPermutation_(useRandomPermutation),
	filePath_("data/lcvrp/" + folderName + "/" + instanceName + ".lcvrp")
{ }

UniqueResult<DataBuildCtx, Error> MyProblemLoader::parseLcVrpFile() const
{
	std::ifstream file(filePath_);

	if (!file.is_open())
	{
		return UniqueResult<DataBuildCtx, Error>::Fail(new Error(ErrorType::PARSER, "Cannot open the file"));
	}

	UniquePtr<DataBuildCtx> buildCtx(new DataBuildCtx());

	std::unordered_map<std::string, LcVrpFragment> parserFragmentsMap = createFragmentParsers(buildCtx);

	std::string line;
	while(std::getline(file, line))
	{
		if (line.empty()) continue;

		//header extraction
		std::string header = "";
		size_t start = line.find_first_not_of(" \t\r\n");
		if (start != std::string::npos)
		{
			size_t end = line.find_first_of(": \t\r\n", start);
			if (end == std::string::npos) {
				header = line.substr(start);
			}
			else {
				header = line.substr(start, end - start);
			}
		}

	
		auto it = parserFragmentsMap.find(header);
		if(it != parserFragmentsMap.end())
		{
			LcVrpFragment& fragment = it->second;
			//check whether this header has not reoccured
			if(fragment.used)
			{
				return UniqueResult<DataBuildCtx, Error>::Fail(new Error(ErrorType::PARSER, fragment.header + " reoccured"));
			}
			fragment.used = true;
			
			//determinig wich function to call
			UniqueResult<void, Error> parseResult;

			switch(fragment.type)
			{
			case FragmentType::INT:
				parseResult = fragment.intParser(line, *(fragment.intTargetPtr));
				break;
			case FragmentType::DOUBLE:
				parseResult = fragment.doubleParser(line, *(fragment.doubleTragetPtr));
				break;
			case FragmentType::LINE:
				parseResult = fragment.lineParser(line, buildCtx);
				break;
			case FragmentType::SECTION:
				parseResult = fragment.sectionParser(file, buildCtx);
				break;
			case FragmentType::END:
				file.close();
				return UniqueResult<DataBuildCtx, Error>::Ok(std::move(buildCtx));
			}

			//check parse result
			if (!parseResult.isSuccess())
			{
				std::vector<UniquePtr<Error>> errors(parseResult.moveErrors());
				errors.push_back(new Error(ErrorType::PARSER, "invalid " + fragment.header + " fragment"));
				file.close();
				return UniqueResult<DataBuildCtx, Error>::Fail(std::move(errors));
			}
			//if it is success, continue
		}
	}

	file.close();

	return UniqueResult<DataBuildCtx, Error>::Fail(new Error(ErrorType::PARSER, "No EOF header"));

}


std::unordered_map<std::string, LcVrpFragment> MyProblemLoader::createFragmentParsers(UniquePtr<DataBuildCtx>& ctx) const
{
	std::unordered_map<std::string, LcVrpFragment> fragmentParsers;

	std::string header = "NAME";

	fragmentParsers.emplace(header, LcVrpFragment::createLineParser(header, parseNameLine));

	header = "DIMENSION";

	fragmentParsers.emplace(header, LcVrpFragment::createIntParser(header, parseIntLine, &(ctx->dimension)));

	header = "CAPACITY";

	fragmentParsers.emplace(header, LcVrpFragment::createIntParser(header, parseIntLine, &(ctx->capacity)));

	header = "DISTANCE";

	fragmentParsers.emplace(header, LcVrpFragment::createDoubleParser(header, parseDoubleLine, &(ctx->distance)));


	header = "EDGE_WEIGHT_TYPE";

	fragmentParsers.emplace(header, LcVrpFragment::createLineParser(header, parseEdgeWeightTypeLine));

	header = "EDGE_WEIGHT_SECTION";

	fragmentParsers.emplace(header, LcVrpFragment::createSectionParser(header, parseEdgeWeightSection));


	header = "NODE_COORD_SECTION";

	fragmentParsers.emplace(header, LcVrpFragment::createSectionParser(header, parseNodeCoordSection));

	header = "DEMAND_SECTION";

	fragmentParsers.emplace(header, LcVrpFragment::createSectionParser(header, parseDemandSection));
	

	header = "DEPOT_SECTION";

	fragmentParsers.emplace(header, LcVrpFragment::createSectionParser(header, parseDepotSection));

	header = "NUM_GROUPS";

	fragmentParsers.emplace(header, LcVrpFragment::createIntParser(header, parseIntLine, &(ctx->numGroups)));


	header = "PERMUTATION";

	fragmentParsers.emplace(header, LcVrpFragment::createLineParser(header, parsePermutationLine));

	header = "EOF";

	fragmentParsers.emplace(header, LcVrpFragment::createEOFParser(header));

	return fragmentParsers;

}

UniqueResult<void, Error> MyProblemLoader::parseNameLine(const std::string& line, UniquePtr<DataBuildCtx>& buildCtx) 
{
	size_t colonPos = line.find(':');
	if (colonPos != std::string::npos) 
	{
		std::string name = line.substr(colonPos + 1);
		size_t start = name.find_first_not_of(" \t\r\n");
		if (start != std::string::npos) 
		{
			name = name.substr(start);
			size_t end = name.find_last_not_of(" \t\r\n");
			name = name.substr(0, end + 1);
		}
		buildCtx->name = name;
		return UniqueResult<void, Error>::Ok();
	}
	else
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Name line is invalid"));
	}
}

UniqueResult<void, Error> MyProblemLoader::parseIntLine(const std::string& line, int& buildCtxField) 
{
	size_t colonPos = line.find(':');
	if (colonPos != std::string::npos)
	{
		try
		{
			buildCtxField = stoi(line.substr(colonPos + 1));
			return UniqueResult<void, Error>::Ok();
		}
		catch (const std::exception& ex)
		{
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, (ex.what())));
		}
	}
	else
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "int line is invalid"));
	}
}

UniqueResult<void, Error>  MyProblemLoader::parseDoubleLine(const std::string& line, double& buildCtxField) 
{
	size_t colonPos = line.find(':');
	if (colonPos != std::string::npos)
	{
		try
		{
			buildCtxField = stod(line.substr(colonPos + 1));
			return UniqueResult<void, Error>::Ok();
		}
		catch (const std::exception& ex)
		{
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, (ex.what())));
		}
	}
	else
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "double line is invalid"));
	}
}

UniqueResult<void, Error>  MyProblemLoader::parseEdgeWeightTypeLine(const std::string& line, UniquePtr<DataBuildCtx>& buildCtx) 
{
	size_t colon_pos = line.find(':');

	if (colon_pos != std::string::npos) 
	{
		std::string type = line.substr(colon_pos + 1);
		size_t start = type.find_first_not_of(" \t\r\n");

		if (start != std::string::npos) 
		{
			type = type.substr(start);
			size_t end = type.find_last_not_of(" \t\r\n");
			type = type.substr(0, end + 1);
		}

		if (type == "EUC_2D") buildCtx->edgeWeightType = EdgeWeightType::EUC2D;
		else if (type == "EXPLICIT") buildCtx->edgeWeightType = EdgeWeightType::EXPLICIT;
		//else edgeWeigtyType = ::UNSET
		return UniqueResult<void, Error>::Ok();
	}
	else
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Edge weight type line is invalid"));
	}

}

UniqueResult<void, Error> MyProblemLoader::parsePermutationLine(const std::string& line, UniquePtr<DataBuildCtx>& buildCtx)
{
	size_t colonPos = line.find(':');
	if (colonPos != std::string::npos) 
	{

		std::vector<int> permutation;
		std::string perm_data = line.substr(colonPos + 1);
		std::istringstream iss(perm_data);
		int customerId;

		while (iss >> customerId) {
			permutation.push_back(customerId);
		}
		
		buildCtx->permutation = std::move(permutation);
		return UniqueResult<void, Error>::Ok();

	}
	else
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Permutation line is invalid"));
	}
}

UniqueResult<void,Error> MyProblemLoader::parseEdgeWeightSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx) 
{
	int dimension = buildCtx->dimension;
	
	if (dimension < 1) return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "invalid dimension, cannot parse further"));
	
	//dimension is valid - matrix is valid
	auto matrixCreationResult =  Matrix<double>::createMatrix(dimension, dimension, 0.0);
	
	UniquePtr<Matrix<double>> matrix = matrixCreationResult.moveValPtr();

	// for reading triangular matrix
	for (int i = 1; i < dimension; ++i) {
		for (int j = 0; j < i; ++j) {
			double weight;
			if(!(file >> weight))
			{
				return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Edge Weight section is invalid"));
			}
			(*matrix)[i][j] = weight;
			(*matrix)[j][i] = weight;
		}
	}

	buildCtx->edgeWeights = std::move(matrix);
	return UniqueResult<void, Error>::Ok();
}

UniqueResult<void, Error> MyProblemLoader::parseNodeCoordSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx) 
{
	
	int dimension = buildCtx->dimension;
	if (dimension < 1) return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "invalid dimension, cannot parse further"));

	std::vector<Coordinate> coordinates(dimension);

	for (int i = 0; i < dimension; ++i) 
	{
		int node_id;
		double x, y;
		if (!(file >> node_id) || !(file >> x) || !(file >> y)) 
		{
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Cooridnate section is invalid"));
		}
		coordinates[node_id - 1] = Coordinate(x, y);
	}

	buildCtx->coordiantes = std::move(coordinates);
	return UniqueResult<void, Error>::Ok();
}

UniqueResult<void, Error> MyProblemLoader::parseDemandSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx)
{

	int dimension = buildCtx->dimension;
	if (dimension < 1) return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "invalid dimension, cannot parse further"));

	std::vector<int> demands(dimension);

	for (int i = 0; i < dimension; ++i)
	{
		int node_id, demand;
		if (!(file >> node_id) || !(file >> demand))
		{
			return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Demand section is invalid"));
		}
		demands[node_id - 1] = demand;
	}

	buildCtx->demands = std::move(demands);
	return UniqueResult<void, Error>::Ok();
}

UniqueResult<void, Error> MyProblemLoader::parseDepotSection(std::ifstream& file, UniquePtr<DataBuildCtx>& buildCtx)
{

	int depot;
	if (!(file >> depot))
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Demand section is invalid"));
	}
	buildCtx->depot = depot;

	int terminator;
	if (!(file >> terminator))
	{
		return UniqueResult<void, Error>::Fail(new Error(ErrorType::PARSER, "Demand section is invalid"));
	}

	return UniqueResult<void, Error>::Ok();

}

UniqueResult<MyProblemData, Error> MyProblemLoader::loadProblem() const
{
	UniqueResult<DataBuildCtx, Error> parseResult = parseLcVrpFile();

	if (!parseResult.isSuccess()) return UniqueResult<MyProblemData, Error>::Fail(parseResult.moveErrors());	
	
	// generate random permutation if needed

	DataBuildCtx& buildCtx = parseResult.getValRef();

	if (useRandomPermutation_) 
	{

		if (buildCtx.depot < 1 || buildCtx.depot > buildCtx.dimension || buildCtx.dimension < 1)
		{
			return  UniqueResult<MyProblemData, Error>::Fail(new Error(ErrorType::VALIDATION, "Depot or dimension is invalid, cannot creatre permutation"));
		}

		int numCustomers = buildCtx.dimension - 1;

		buildCtx.permutation = generateRandomPermutation(numCustomers, buildCtx.depot);
	}

	//build edge weight matrix for EUC2D

	if (buildCtx.edgeWeightType == EdgeWeightType::EUC2D) 
	{
		if(buildCtx.dimension <= 0 || buildCtx.coordiantes.size()!=buildCtx.dimension)
		{
			return UniqueResult<MyProblemData, Error>::Fail(new Error(ErrorType::VALIDATION, "cooridnates size is not equal to dimension"));
		}

		int dim = buildCtx.dimension;

		auto matrixCreationResult = Matrix<double>::createMatrix(dim, dim, 0.0);

		if(!matrixCreationResult.isSuccess()) 
			return UniqueResult<MyProblemData, Error>::Fail(matrixCreationResult.moveErrors());

		UniquePtr<Matrix<double>> matrix(matrixCreationResult.moveValPtr());

		for(int i = 0; i < dim; i++)
		{
			for(int j = 0; j <= i; j++)
			{
			double dx = buildCtx.coordiantes[i].x - buildCtx.coordiantes[j].x;
			double dy = buildCtx.coordiantes[i].y - buildCtx.coordiantes[j].y;
			
			double weight = sqrt(dx * dx + dy * dy);

			(*matrix)[i][j] = weight;
			(*matrix)[j][i] = weight;
			}
		}

		buildCtx.edgeWeights = std::move(matrix);

	}

	return MyProblemData::createMyProblemData(buildCtx);
}

std::vector<int> MyProblemLoader::generateRandomPermutation(int numCustomers, int depotId) const
{
	std::vector<int> permutation;

	permutation.reserve(numCustomers);

	for(int i = 1; i < depotId; i++)
	{
		permutation.push_back(i);
	}

	//depot node is not included in the permutation

	for (int i = depotId + 1; i <= numCustomers + 1; i++) 
	{
		permutation.push_back(i);
	}

	std::mt19937 gen(RANDOM_PERMUTATION_SEED);
	shuffle(permutation.begin(), permutation.end(), gen);
	return permutation;
}