#include "CFlightInfo.h"
#include "CCompStringException.h"

CFlightInfo::CFlightInfo(const int flightNumber, const string destenation, const int flightTime,
	const int flightDistance)
{
	setFlightNumber(flightNumber);
	setDestenation(destenation);
	setFlightTime(flightTime);
	setFlightDistance(flightDistance);
}
CFlightInfo::CFlightInfo(const CFlightInfo& other)
{
	setDestenation(other.destination);
	setFlightDistance(other.flightDistance);
	setFlightNumber(other.flightNumber);
	setFlightTime(other.flightTime);
}

CFlightInfo::~CFlightInfo()
{
}
const int CFlightInfo::getFlightNumber() const
{
	return flightNumber;
}
const string CFlightInfo::getDestenation() const
{
	return destination;
}
const int CFlightInfo::getFlightTime() const
{
	return flightTime;
}
const int CFlightInfo::getFlightDistance() const
{
	return flightDistance;
}
bool CFlightInfo::setFlightNumber(const int flightNumber)
{
	if (flightNumber <= 0)
	{
		throw CCompStringException("invad flight number");
	}
	
	this->flightNumber = flightNumber;
	return true;
	
}
bool CFlightInfo::setDestenation(const string destenation)
{
	if (destenation.empty()|| destenation.length()>MAX_STRING)
	{
		throw CCompStringException("invalid destenation name");
	}
	
	this->destination = destenation;
	return true;
	
}
bool CFlightInfo::setFlightTime(const int flightTime)
{
	if (flightTime <= 0)
	{
		throw CCompStringException("invalid flight time");
	}
	
	this->flightTime = flightTime;
	return true;
	
}
bool CFlightInfo::setFlightDistance(const int flightDistance)
{
	if (flightDistance <= 0)
	{
		throw CCompStringException(" invalid flight distance");
	}
	this->flightDistance = flightDistance;
	return true;
	
}

ostream& operator<<(ostream& os, const CFlightInfo& cFlightInfo)
{
	os << "flight info dest: " << cFlightInfo.destination << " Number "<< cFlightInfo.flightNumber<< " minutes "<< cFlightInfo.flightTime<< "KM "<<cFlightInfo.flightDistance <<endl;
	return os;
}

bool CFlightInfo::operator==(const CFlightInfo& other) const
{
	return other.flightNumber == flightNumber;
}

bool CFlightInfo::operator!=(const CFlightInfo& other) const
{
	return !(*this == other);
}
const CFlightInfo& CFlightInfo::operator=(const CFlightInfo& other)
{
	if (this != &other)
	{
		flightDistance = other.flightDistance;
		flightNumber = other.flightNumber;
		flightTime = other.flightTime;
		destination = other.destination;
	}
	return *this;
}
CFlightInfo::operator int() const
{
	return flightTime;
}
istream& operator>>(istream& in, CFlightInfo& f)
{

	in  >> f.destination >> f.flightNumber  >> f.flightTime  >> f.flightDistance ;
	return in;
}