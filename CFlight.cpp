#include "CFlight.h"
#include"CCompLimitException.h"


CFlight::CFlight(const CFlightInfo data, CPlane* plane) :data(data), plane(plane), numOfMembers(0)
{	
	for (int i = 0; i < MAX_CREW; ++i) 
	{
		members[i] = nullptr;
	}
}

CFlight::CFlight(const CFlight& other):data(other.data), plane(other.plane)
{
	copyMembers(members,other.members,numOfMembers,other.numOfMembers);
	numOfMembers = other.numOfMembers;
}
CFlight::~CFlight()
{}

bool CFlight::operator==(const CFlight& other) const
{
	return other.data == data;
}
void freeFlights(int & count, CFlight** flights)
{
	for (int i = 0; i < count; i++)
	{
		delete flights[i];
		flights[i] = nullptr;
	}
	count = 0;
}
const int CFlight::getFlightNumber() const
{
	return data.getFlightNumber();
}

ostream& operator<<(ostream& os, const CFlight& cFlight)
{
	os<< cFlight.data << endl;
	if (cFlight.plane != nullptr)
	{
		os << *(cFlight.plane) << endl;
	}
	else
	{
		os << "No plane assign yet"<<endl;
	}
	os << "There are " << cFlight.numOfMembers << " members in the flight: " << endl;
	for (int i = 0; i < cFlight.numOfMembers; i++)
	{
		os << *cFlight.members[i];
	}
	return os;
}
bool CFlight::operator+(CCrewMember* member)
{
	if (numOfMembers >= MAX_CREW)
	{
		throw CCompLimitException(MAX_CREW);
	}
	if (isMemberExistInFArr(member->getWorkerName(), members, numOfMembers))
	{
		return false;
	}
	members[numOfMembers] = member;
	numOfMembers++;
	return true;
}
const CFlight& CFlight::operator=(const CFlight& other)
{
	if (this != &other)
	{
		numOfMembers = other.numOfMembers;
		data = other.data;
		plane = other.plane;
		copyMembers(members, other.members, numOfMembers, other.numOfMembers);
	}
	return *this;
}
void CFlight::setPlane(CPlane* newPlane)
{
	plane = newPlane;
}
CPlane* CFlight::getPlane() const
{
	return plane;
}
const int CFlight::getPilotCount() const
{
	int count = 0;
	for (int i = 0; i < numOfMembers; i++)
	{
		Pilot* temp = dynamic_cast<Pilot*>(members[i]);
		if (temp)
		{
			count++;
		}
	}
	return count;
}
const int CFlight::getSeniorHostCount() const
{
	int count = 0;
	for (int i = 0; i < numOfMembers; i++)
	{
		Host* temp = dynamic_cast<Host*>(members[i]);
		if (temp)
		{
			if (temp->getTypeOfHost() == Host::SENIOR)
			{
				count++;
			}
		}
	}
	return count;
}
const int CFlight::getFlightTime() const
{
	return data.getFlightTime();
}
const CFlightInfo CFlight::getFlightInfo()const
{
	return data;
}
 CCrewMember*  CFlight::getElement(const int i) const
{
	 if (i < 0 || i >= numOfMembers)
	 {
		 throw CCompLimitException(numOfMembers);
	 }
	return members[i];
}
const int  CFlight::getNumOfMembers() const
{
	return numOfMembers;
}
istream& operator>>(istream& in, CFlight& f)
{
	int hasPlane;
	in  >> f.data  ;
	in >> hasPlane;
	if (hasPlane)
	{
		int id;
		in >> id;
		f.plane = new CPlane("temp", 1, id);
	}
	return in;
}