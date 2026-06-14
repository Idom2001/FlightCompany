#pragma once
#include <iostream>

class CFlightCompException :public std::exception
{
public:
	CFlightCompException(){}
	virtual void show()const
	{
		std::cout << "An issue occurred during the flight operation" << std::endl;
	}
};

