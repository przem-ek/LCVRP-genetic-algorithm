#pragma once
#include<vector>
#include "RefCounter.hpp"
#include "UniquePtr.hpp"

template<typename T>
class SharedPtr
{
public:

	SharedPtr();
	SharedPtr(T* ptr);
	SharedPtr(const SharedPtr<T>& other);
	SharedPtr(SharedPtr<T>&& other) noexcept;
	SharedPtr(UniquePtr<T>&& uniquePtr) noexcept;
	~SharedPtr();

	T& operator*() const;
	T* operator->() const;
	explicit operator bool() const;
	SharedPtr<T>& operator=(SharedPtr<T> other);

	int useCount() const;

private:

	T* dataPtr;
	RefCounter* counter;
};

template<typename T>
SharedPtr<T>::SharedPtr() :
	dataPtr(nullptr),
	counter(nullptr)
{
}


template<typename T>
SharedPtr<T>::SharedPtr(T* ptr) :
	dataPtr(ptr),
	counter(ptr ? new RefCounter() : nullptr)
{
}

template<typename T>
SharedPtr<T>::SharedPtr(const SharedPtr<T>& other) :
	dataPtr(other.dataPtr),
	counter(other.counter)
{
	if (counter) counter->inc();
}

template<typename T>
SharedPtr<T>::~SharedPtr()
{

	if (counter && counter->dec() == 0)
	{
		delete dataPtr;
		delete counter;
	}
}

template<typename T>
T& SharedPtr<T>::operator*() const
{
	return *dataPtr;
}

template<typename T>
T* SharedPtr<T>::operator->() const
{
	return dataPtr;
}

template<typename T>
SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<T> other)
{
	std::swap(dataPtr, other.dataPtr);
	std::swap(counter, other.counter);
	return *this;
}

template<typename T>
SharedPtr<T>::SharedPtr(SharedPtr<T>&& other) noexcept :
	dataPtr(other.dataPtr),
	counter(other.counter)
{
	other.dataPtr = nullptr;
	other.counter = nullptr;
}

template<typename T>
SharedPtr<T>::SharedPtr(UniquePtr<T>&& uniquePtr) noexcept :
	dataPtr(uniquePtr.dataPtr),
	counter(uniquePtr.dataPtr ? new RefCounter() : nullptr)
{
	uniquePtr.dataPtr = nullptr;
}
template<typename T>
SharedPtr<T>::operator bool() const
{
	return dataPtr;
}

template<typename T>
int SharedPtr<T>::useCount() const
{
	return counter ? counter->get() : 0;
}