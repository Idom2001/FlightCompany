#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include "CFlight.h"
#include "Pilot.h"
#include"Host.h"
using namespace std;

class CPlane;
class CCrewMember;
#define MAX_CREWS 100
#define MAX_PLANES 100
#define MAX_FLIGHT 100

class CFlightCompany
{
	friend ostream& operator<<(ostream& os, const CFlightCompany& cCompany);

private:
	string companyName;
	int numOfMembers;
	int numOfPlans;
	int numOfFlights;
	CCrewMember* members[MAX_CREWS];
	CPlane* planes[MAX_PLANES];
	CFlight* flights[MAX_FLIGHT];


public:
	CFlightCompany() = delete;
	CFlightCompany(const string companyName);
	CFlightCompany(const string fileName, int num);
	CFlightCompany(const CFlightCompany& other)=delete;
	void initArrs();
	~CFlightCompany();
	const string getCompanyName() const;
	bool setName(const string companyName);
	bool addCrewMember(const CCrewMember& crew);
	bool addPlane(const CPlane& plane);
	bool addFlight(const CFlight& flight);
	CFlight * getFlightByNumber(const int number) const;
	CCrewMember* GetCrewMember(const int index) const;
	bool  addCrewToFlight(const int index, const int flightNumber);
	const CFlightCompany& operator=(const CFlightCompany& other);
	void copyFlights(const CFlightCompany& other);
	void copyPlans(const CFlightCompany& other);
	const int getCargoCount() const;
	void PilotsToSimulator()const;
	void holidayGift()const;
	void changeUniform()const;
	bool takeOff(const int flightNum);
	CFlight* getFligthByNum(const int flightNum)const;
	void boarding(CFlight& flight) const;
	 CPlane& operator[](const int index)const;
	void setNumOfMembers(const int num);
	void setNumOfPlanes(const int num);
	void writeCompanyToFile(const string fileName)const;
	int getNumOfMembers()const;
	CPlane* getPlaneById(const int id)const;
	
};

