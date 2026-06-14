#pragma once
#include <iostream>
#include <string>
#include "CAddress.h"


using namespace std;

class CCrewMember
{
	friend void freeMembers(int & count, CCrewMember** members);
	friend ostream& operator<<(ostream& os, const CCrewMember& cCrewMember);
	friend bool copyMembers(CCrewMember** members, const CCrewMember* const* others,int count1,const int count2);
	friend bool isMemberExistInFArr(const string memberName, CCrewMember** members, const int count);
protected:
	string workerName;
	int airTime;
public:
	virtual CCrewMember* clone() const = 0;
	CCrewMember() = delete;
	CCrewMember(const string workerName, const int airTime = 0);
	CCrewMember(const CCrewMember& other);
	virtual ~CCrewMember();
	const int getAirTime() const;
	const string getWorkerName() const;
	bool setWorkerName(const string workerName);
	bool operator==(const CCrewMember& other) const;
	const CCrewMember& operator=(const CCrewMember& other);
	virtual const bool operator+=(const int airTime);
	virtual void holidayGift()const;
	virtual void changeUniform() const= 0;
	virtual void boarding(const int airTime);
	virtual void print(ostream& os)const;

};

