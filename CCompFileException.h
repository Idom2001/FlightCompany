#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "CFlightCompException.h"

class CCompFileException :public CFlightCompException
{
public:
	std::string fileName;
public:
	CCompFileException() = delete;
	CCompFileException(const std::string fileName):fileName (fileName){}
	void show()const
	{
		CFlightCompException::show();
		std::cout << "can't open the file:" << fileName;
	}
};

