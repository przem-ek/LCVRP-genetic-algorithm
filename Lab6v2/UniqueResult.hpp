#pragma once

#include<vector>
#include<utility>
#include <stdexcept>

#include "UniquePtr.hpp"

template<typename T, typename E>
class UniqueResult
{
public: 
	
	//takes ownership

	UniqueResult() = delete;

	UniqueResult(UniquePtr<T>&& valPtr);
	UniqueResult(UniquePtr<E>&& error);

	UniqueResult(std::vector<UniquePtr<E>>&& errors) noexcept;

	UniqueResult(const UniqueResult<T, E>& other) = delete;
	UniqueResult(UniqueResult<T, E>&& other) noexcept;

	~UniqueResult() = default;

	static UniqueResult<T, E> Ok(UniquePtr<T>&& value);
	static UniqueResult<T, E> Fail(UniquePtr<E>&& error);
	static UniqueResult<T, E> Fail(std::vector<UniquePtr<E>>&& errors) noexcept;

	UniqueResult<T, E>& operator=(const UniqueResult<T, E> other) = delete;
	UniqueResult<T, E>& operator=(UniqueResult<T, E>&& other) noexcept;

	explicit operator bool() const;
	bool isSuccess() const;

	T& getValRef();
	UniquePtr<T> moveValPtr();
	
	const std::vector<UniquePtr<E>>& getErrorsRef() const;
	std::vector<UniquePtr<E>> moveErrors();

private:

	UniquePtr<T> val_;
	std::vector<UniquePtr<E>> errors_;

};

template<typename T, typename E>
UniqueResult<T,E>::UniqueResult(UniquePtr<T>&& val):
	val_(std::move(val)),
	errors_()
{}

template<typename T, typename E>
UniqueResult<T, E>::UniqueResult(UniquePtr<E>&& error):
	val_(),
	errors_()
{
	errors_.push_back(std::move(error));
}

template<typename T, typename E>
UniqueResult<T, E>::UniqueResult(std::vector<UniquePtr<E>>&& errors) noexcept :
	val_(nullptr),
	errors_(std::move(errors))
{}

template<typename T, typename E>
UniqueResult<T, E>::UniqueResult(UniqueResult&& other) noexcept :
	val_(std::move(other.val_)),
	errors_(std::move(other.errors_))
{

}

template<typename T, typename E>
UniqueResult<T, E> UniqueResult<T,E>::Ok(UniquePtr<T>&& val)
{
	return UniqueResult<T,E>(std::move(val));
}

template<typename T, typename E>
UniqueResult<T, E> UniqueResult<T, E>::Fail(UniquePtr<E>&& error)
{
	return UniqueResult<T, E>(std::move(error));
}

template<typename T, typename E>
UniqueResult<T, E> UniqueResult<T, E>::Fail(std::vector<UniquePtr<E>>&& errors) noexcept
{
	return UniqueResult<T, E>(std::move(errors));
}

template<typename T, typename E>
bool UniqueResult<T, E>::isSuccess() const
{
	return static_cast<bool>(val_);
}

template<typename T, typename E>
UniqueResult<T, E>::operator bool() const
{
	return val_;
}

template<typename T, typename E>
T& UniqueResult<T, E>::getValRef()
{
	if (val_) 
	{
		return *val_;
	} 
	else 
	{
		throw std::logic_error("Cannot get value from error result");
	}
}

template<typename T, typename E>
UniquePtr<T> UniqueResult<T, E>::moveValPtr()
{
	return std::move(val_);
}

template<typename T, typename E>
const std::vector<UniquePtr<E>>& UniqueResult<T,E>::getErrorsRef() const
{
	return errors_;
}
template<typename T, typename E>
std::vector<UniquePtr<E>> UniqueResult<T, E>::moveErrors()
{
	return std::move(errors_);
}

template<typename T, typename E>
UniqueResult<T, E>& UniqueResult<T,E>::operator=(UniqueResult<T, E>&& other) noexcept
{
	if (this != &other)
	{
		val_ = std::move(other.val_);
		errors_ = std::move(other.errors_);
	}
	return *this;

}


//------- <void,E> -------

template<typename E>
class UniqueResult<void, E>
{
public:

	UniqueResult();
	UniqueResult(UniquePtr<E>&& error);
	UniqueResult(std::vector<UniquePtr<E>>&& errors) noexcept;
	UniqueResult(const UniqueResult<void, E>& other) = delete;

	UniqueResult(UniqueResult<void, E>&& other) noexcept;

	~UniqueResult() = default;

	static UniqueResult<void, E> Ok();
	static UniqueResult<void, E> Fail(UniquePtr<E>&& error);
	static UniqueResult<void, E> Fail(std::vector<UniquePtr<E>>&& errors) noexcept;

	UniqueResult<void, E>& operator=(const UniqueResult<void, E>& other) = delete;
	UniqueResult<void, E>& operator=(UniqueResult<void, E>&& other) noexcept;

	bool isSuccess();

	const std::vector<UniquePtr<E>>& getErrorsRef() const;
	std::vector<UniquePtr<E>> moveErrors();

private:

	std::vector<UniquePtr<E>>errors_;

};

template<typename E>
UniqueResult<void, E>::UniqueResult() :
	errors_()
{
}

template<typename E>
UniqueResult<void, E>::UniqueResult(UniquePtr<E>&& error) :
	errors_()
{
	errors_.push_back(std::move(error));
}

template<typename E>
UniqueResult<void, E>::UniqueResult(std::vector<UniquePtr<E>>&& errors) noexcept :
	errors_(std::move(errors))
{
}
template<typename E>
UniqueResult<void, E>::UniqueResult(UniqueResult&& other) noexcept:
	errors_(std::move(other.errors_))
{ }

template<typename E>
UniqueResult<void, E> UniqueResult<void, E>::Ok()
{
	return UniqueResult<void, E>();
}

template<typename E>
UniqueResult<void, E> UniqueResult<void, E>::Fail(UniquePtr<E>&& error)
{
	return UniqueResult<void, E>(std::move(error));
}

template<typename E>
UniqueResult<void, E> UniqueResult<void, E>::Fail(std::vector<UniquePtr<E>>&& errors) noexcept
{
	return UniqueResult<void, E>(std::move(errors));
}

template<typename E>
bool UniqueResult<void, E>::isSuccess()
{
	return errors_.empty();
}

template<typename E>
const std::vector<UniquePtr<E>>& UniqueResult<void, E>::getErrorsRef() const
{
	return errors_;
}

template<typename E>
std::vector<UniquePtr<E>> UniqueResult<void, E>::moveErrors()
{
	return std::move(errors_);
}

template<typename E>
UniqueResult<void, E>& UniqueResult<void, E>::operator=(UniqueResult<void, E>&& other) noexcept
{
	if (this != &other)
	{
		errors_ = std::move(other.errors_);
	}
	return *this;

}

//same types are invalid
template<typename T>
class UniqueResult<T, T>;
