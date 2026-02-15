#pragma once
#include<string>


enum class ErrorType
{
	PARSER,
	VALIDATION,
};

class Error 
{
public:

	Error(ErrorType type, const std::string& msg);
	std::string what() const;

private:

	std::string msg_;
	ErrorType type_;
};