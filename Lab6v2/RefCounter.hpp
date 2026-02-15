#pragma once

class RefCounter
{
public:
	RefCounter();
	int inc();
	int dec();
	int get();

private:
	int count;
};