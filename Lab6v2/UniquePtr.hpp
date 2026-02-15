#pragma once

template<typename T>
class SharedPtr;


template<typename T>
class UniquePtr
{

public:

	friend class SharedPtr<T>;

	UniquePtr();
	UniquePtr(T* ptr);
	UniquePtr(const UniquePtr<T>& other) = delete;
	UniquePtr(UniquePtr<T>&& other) noexcept;
	~UniquePtr();

	T& operator*() const;
	T* operator->() const;
	explicit operator bool() const;

	UniquePtr<T>& operator=(const UniquePtr<T>& other) = delete;
	UniquePtr<T>& operator=(UniquePtr<T>&& other) noexcept;

private:
	T* dataPtr;
};

template<typename T>
UniquePtr<T>::UniquePtr() :
	dataPtr(nullptr)
{}


template<typename T>
UniquePtr<T>::UniquePtr(T* ptr): 
	dataPtr(ptr)
{}

template<typename T>
UniquePtr<T>::UniquePtr(UniquePtr<T>&& other) noexcept :
	dataPtr(other.dataPtr)
{
	other.dataPtr = nullptr;
}

template<typename T>
UniquePtr<T>::~UniquePtr()
{
	delete dataPtr;
}

template<typename T>
T& UniquePtr<T>::operator*() const
{
	return *dataPtr;
}

template<typename T>
T* UniquePtr<T>::operator->() const
{
	return dataPtr;
}


template<typename T>
UniquePtr<T>::operator bool() const
{
	return dataPtr;
}

template<typename T>
UniquePtr<T>& UniquePtr<T>::operator=(UniquePtr<T>&& other) noexcept
{
	if (other.dataPtr != dataPtr) 
	{

		delete dataPtr;
		dataPtr = other.dataPtr;
		other.dataPtr = nullptr;
	}

	return *this;
}