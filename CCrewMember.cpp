#include "CCrewMember.h"
#include"CCompStringException.h"

CCrewMember::CCrewMember(const string workerName, const int airTime) 
{
	if (airTime < 0)
	{
		throw CCompStringException("air time can't be negetive number.");
	
	}
	this->airTime = 0;
	if (!setWorkerName(workerName))
	{
		cout << "error update worker name" << endl;
	}
	*this += airTime;
	
}
CCrewMember::CCrewMember(const CCrewMember& other) 
{
	setWorkerName(other.workerName);
	this->airTime = 0;
	*this += other.airTime;
}
CCrewMember::~CCrewMember()
{}
const int CCrewMember::getAirTime() const
{
	return airTime;
}
const string CCrewMember::getWorkerName() const
{
	return workerName;
}


bool CCrewMember::setWorkerName(const string workerName)
{
	if (!workerName.empty())
	{
		this->workerName = workerName;
		return true;
	}
	return false;
}



ostream& operator<<(ostream& os, const CCrewMember& cCrewMember)
{

	cCrewMember.print(os);
	return os;
}
bool CCrewMember::operator==(const CCrewMember& other) const
{
	return other.workerName == workerName;
}
const CCrewMember& CCrewMember::operator=(const CCrewMember& other)
{
	if (this != &other)
	{
		workerName = other.workerName;
		airTime = other.airTime;
	}
	return *this;
}
const bool CCrewMember::operator+=(const int airTime)
{
	if (airTime < 0)
	{
		throw CCompStringException("Air time cannot be negative.");
	}
	this->airTime += airTime;
	return true;
}
void freeMembers(int & count, CCrewMember **members)
{
	for (int i = 0; i < count; i++)
	{
		delete members[i];
		members[i] = nullptr;
	}
	count = 0;
}

bool copyMembers(CCrewMember** members, const CCrewMember* const* others,int count1,const int count2)
{
	freeMembers(count1, members);
	for (int i = 0; i < count2; i++)
	{
		members[i] = others[i]->clone();  

		if (!members[i]) 
		{
			freeMembers(i, members);
			return false;
		}
	}
	return true;
}
bool isMemberExistInFArr(const string memberName, CCrewMember** members,const int count) 
{
	for (int i = 0; i < count; i++)
	{
		if (memberName == members[i]->getWorkerName())
		{
			return true;
		}
	}
	return false;
}
void CCrewMember::holidayGift() const
{
	cout << this->getWorkerName() << "thanking the company for receiving the holiday gift." << endl;
}
void CCrewMember::boarding(const int airTime)
{
	if (airTime < 0)
	{
		throw CCompStringException("air time can't be negetive number.");
	}
	*this += airTime;
}
void CCrewMember::print(ostream& os)const
{
	os  << workerName << " minutes " << airTime << endl;
}
