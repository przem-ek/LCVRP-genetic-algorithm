#pragma once
#include<vector>
#include <stdexcept>
#include<string>
#include "UniqueResult.hpp"
#include "Error.hpp"

template <typename T>
class Matrix
{
public:

	Matrix() = delete;

	static UniqueResult<Matrix, Error> createMatrix(int dimM, int dimN, const T& baseVal);
	static UniqueResult<Matrix, Error> createMatrix(std::size_t dimM, std::size_t dimN, const T& baseVal);

	std::size_t getDimM() { return dimM_; }
	std::size_t getDimN() { return dimN_; }

	T* operator[](std::size_t idx) { return &data_[idx*dimM_]; }
	const T* operator[](std::size_t idx) const { return &data_[idx*dimM_]; }

private:

	Matrix(std::size_t dimM, std::size_t dimN, const T& baseVal);

	std::size_t dimM_;
	std::size_t dimN_;

	std::vector<T> data_;

};

template <typename T>
Matrix<T>::Matrix(std::size_t dimM, std::size_t dimN, const T& baseVal) :
	dimM_(dimM),
	dimN_(dimN),
	data_(dimM*dimN, baseVal)
{}

template <typename T>
UniqueResult<Matrix<T>, Error> Matrix<T>::createMatrix(int dimM, int dimN, const T& baseVal)
{
	if (dimM <= 0 || dimN <= 0) 
	{
		Error* error = new Error(ErrorType::VALIDATION, "invalid dimensions: " + std::to_string(dimM) + " x " + std::to_string(dimN));
		return UniqueResult<Matrix<T>, Error>::Fail(error);
	}
	else
	{
		return UniqueResult<Matrix<T>, Error>::Ok(new Matrix(static_cast<std::size_t>(dimM), static_cast<std::size_t>(dimN), baseVal));
	}

}

template <typename T>
UniqueResult<Matrix<T>, Error> Matrix<T>::createMatrix(std::size_t dimM, std::size_t dimN, const T& baseVal)
{
	if (dimM == 0 || dimN == 0)
	{
		Error* error = new Error(ErrorType::VALIDATION, "invalid dimensions: " + std::to_string(dimM) + " x " + std::to_string(dimN));
		return UniqueResult<Matrix<T>, Error>::Fail(error);
	}
	else
	{
		return UniqueResult<Matrix<T>, Error>::Ok(new Matrix(dimM, dimN, baseVal));
	}

}




