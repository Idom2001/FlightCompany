#include "CPlane.h"
#include "CCompStringException.h"

int CPlane::startId = 100;

CPlane::CPlane(const string modelName, const int numOfChairs)
{
	this->serialNumber = startId;
	if (!setModelName(modelName))
	{
		throw CCompStringException("error update model name");
	}
	if (!setNumOfChairs(numOfChairs))
	{
		throw CCompStringException("error update num of chairs");
	}
	startId++;
}
CPlane::CPlane(const string modelName, const int numOfChairs, int serialNumber):modelName(modelName), numOfChairs(numOfChairs), serialNumber(serialNumber)
{
}

CPlane::CPlane(const CPlane& other)
{
	setSerialNumber(other.serialNumber);
	setModelName(other.modelName);
	setNumOfChairs(other.numOfChairs);
}
CPlane::~CPlane()
{

}
const int CPlane::getSerialNumber() const
{
	return serialNumber;
}
const string CPlane::getModelName() const
{
	return modelName;
}
const int CPlane::getNumOfChairs() const
{
	return numOfChairs;
}
bool CPlane::setSerialNumber(const int serialNumber)
{
	if (serialNumber > 0)
	{
		this->serialNumber = serialNumber;
		return true;
	}
	return false;
}
bool CPlane::setModelName(const string modelName)
{
	if (!modelName.empty())
	{
		this->modelName = modelName;
		return true;
	}
	return false;
}
bool CPlane::setNumOfChairs(const int numOfChairs)
{
	if (numOfChairs > 0)
	{
		this->numOfChairs = numOfChairs;
		return true;
	}
	return false;
}


const CPlane& CPlane::operator++()
{
	numOfChairs++;
	return *this;
}
CPlane CPlane::operator++(int)
{
	CPlane temp(*this);
	numOfChairs++;
	return temp;
}
ostream& operator<<(ostream& os, const CPlane& cPlane)
{
	cPlane.print(os);
	return os;
}
const CPlane& CPlane::operator=(const CPlane& other)
{
	if (this != &other)
	{
		serialNumber = other.serialNumber;
		modelName = other.modelName;
		numOfChairs = other.numOfChairs;
	}
	return *this;
}
bool CPlane::operator==(const CPlane& other) const
{
	return  other.serialNumber == serialNumber;
}
void freePlanes(int & count, CPlane** planes)
{
	for (int i = 0; i < count; i++)
	{
		delete planes[i];
		planes[i] = nullptr;
	}
	count = 0;
}
void CPlane::print(ostream& os) const
{
	os << "plan " << serialNumber << " degem " << modelName << " seats " << numOfChairs << endl;

}
istream& operator>>(istream& in, CPlane &p)
{
	in  >> p.serialNumber >> p.modelName >> p.numOfChairs ;
	return in;
}
CPlane* CPlane::clone() const 
{
	return new CPlane(*this);  
}
