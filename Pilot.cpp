#include "Pilot.h"
#include "CCompStringException.h"

#define DISCOUNT_FOR_CAP 0.1
Pilot::Pilot(const string workerName,const bool isCapitan, const int airTime , const CAddress* address ):CCrewMember(workerName,airTime),isCapitan(isCapitan)
{
	if (address)
	{
		this->address = new CAddress(*address);
		if (!address)
		{
			cout << "error in adress"<<endl;
		}
	}
	else
	{
		this->address = nullptr;
	}
}
Pilot::Pilot(const Pilot& other):CCrewMember(other),isCapitan(other.isCapitan)
{
	if (other.address)
		address = new CAddress(*other.address);
	else
		address = nullptr;
}
Pilot::~Pilot()
{
	delete address;
	address = nullptr;
}
void Pilot::PilotsToSimulator() const
{
	cout <<"Pilot " << workerName << " got the message will come soon" << endl;
}
void Pilot::changeUniform()const
{
	cout << workerName << " this is the fifth time I get a new uniform – this is a waste of money!"<<endl;
}
ostream& operator<<(ostream& os, const Pilot& pilot)
{
	pilot.print(os);
	return os;
}
void Pilot::print(ostream& os) const
{
	os << "Pilot ";
	CCrewMember::print(os);
	if (address)
	{
		os << *address;
	}
	if (!isCapitan)
	{
		os << " not ";
	}
	os << "a capitan"  << endl;
}
const Pilot& Pilot::operator=(const Pilot& other)
{
	if (this != &other)
	{
		CCrewMember::operator=(other);
		delete address;
		if (other.address)
		{
			address = new CAddress(*other.address);
		}			
		else
		{
			address = nullptr;
		}
		isCapitan = other.isCapitan;
	}
	return *this;
}
bool Pilot::operator==(const Pilot& other) const
{
	return CCrewMember::operator==(other)&& this->address== other.address;
}


Pilot* Pilot::clone() const {
	return new Pilot(*this);
}

void Pilot::boarding(const int airTime)
{

	if (airTime < 0)
	{
		throw CCompStringException("air time can't be negetive number.");
	}
	*this += airTime;
}
const bool Pilot::operator+=(const int airTime)
{
	if (airTime < 0)
	{
		throw CCompStringException("Air time cannot be negative.");
	}
	if (isCapitan)
	{
		return CCrewMember::operator+=(airTime + (int)(airTime * DISCOUNT_FOR_CAP));
	}
	else
	{
		return CCrewMember::operator+=(airTime);
	}
}
istream& operator>>(istream& in, Pilot& p)
{
	int isAddress;
	in  >> p.workerName  >> p.airTime  >> isAddress;
	if (isAddress)
	{
		p.address = new CAddress(10,"temp", "temp");
		if (!p.address)
		{
			return in;
		}
		in >> *p.address;
	}
	in  >> p.isCapitan;
	return in;
}
CAddress* Pilot::GetAddress()const
{

	return address;
}
bool Pilot::getIsCapitan()const
{
	return isCapitan;
}