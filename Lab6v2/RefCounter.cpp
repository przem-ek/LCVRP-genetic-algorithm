#include "RefCounter.hpp"

RefCounter::RefCounter()
	:count(1)
{}

int RefCounter::inc() 
{
	return ++count;
}

int RefCounter::dec()
{
	return --count;
}

int RefCounter::get()
{
	return count;
}