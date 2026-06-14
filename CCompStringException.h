#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "CFlightCompException.h"


class CCompStringException:public CFlightCompException
{
private:
	std::string problem;
public:
	CCompStringException() = delete;
	CCompStringException(const std::string problem):problem(problem){}
	void show() const
	{
		CFlightCompException::show();
		std::cout << problem << std::endl;
	}
};

