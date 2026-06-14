#pragma once
#pragma once
#include "CFlightInfo.h"
#include "CPlane.h"
#include "CCrewMember.h"
#include "Pilot.h"
#include "Host.h"

#define MAX_CREW 100
class CFlight
{
	friend ostream& operator<<(ostream& os, const CFlight& cFlight);
	friend void freeFlights(int & count, CFlight** flights);
	friend istream& operator>>(istream& in, CFlight& f);

private:
	int numOfMembers;
	CFlightInfo data;
	CPlane* plane;
	CCrewMember* members[MAX_CREW];
public:
	CFlight() = delete;
	CFlight(const CFlightInfo data, CPlane* plane = nullptr);
	CFlight(const CFlight& other);
	~CFlight();
	const int getFlightNumber() const;
	bool operator==(const CFlight& other) const;
	bool operator+(CCrewMember* member);
	const CFlight& operator=(const CFlight& other);
	void setPlane(CPlane* newPlane);
	 CPlane* getPlane() const;
	const int getPilotCount() const;
	const int getSeniorHostCount() const;
	const int getFlightTime() const;
	const CFlightInfo getFlightInfo()const;
	CCrewMember* getElement(const int i) const;
	const int getNumOfMembers() const;
	
};

