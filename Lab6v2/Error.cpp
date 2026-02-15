#include "Error.hpp"

Error::Error(ErrorType type, const std::string& msg):
	type_(type),
	msg_(msg)
{ }

std::string Error::what() const
{

	std::string result;

	switch(type_)
	{
		case ErrorType::PARSER: 
			result = "PARSER";
			break;
	
		case ErrorType::VALIDATION: 
			result = "VALIDATION";
			break;

		default:
			result = "UNKNOWN";
	}

	return result + " ERROR: " + msg_;
}