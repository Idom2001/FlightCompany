#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "CFlightCompException.h"
class CCompLimitException:public CFlightCompException
{
private:
	int num;
public:
	CCompLimitException() = delete;
	CCompLimitException(const int num):num(num){}
	void show()const
	{
		CFlightCompException::show();
		std::cout << "Operation failed: index out of bounds or array is full (limit is"  << num<< ")"<< std::endl;
	}
};

