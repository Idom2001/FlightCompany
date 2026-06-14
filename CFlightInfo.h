#pragma once
#include <iostream>
#include <string>
using namespace std;

#define MAX_STRING 255

class CFlightInfo
{
	friend ostream& operator<<(ostream& os, const CFlightInfo& cFlightInfo);
	friend istream& operator>>(istream& in, CFlightInfo& f);
private:
	int flightNumber;
	string destination;
	int flightTime;
	int flightDistance;
public:
	CFlightInfo() = delete;
	CFlightInfo(const int flightNumber, const string destination, const int flightTime, const int flightDistance);
	CFlightInfo(const CFlightInfo& other);
	~CFlightInfo();
	const int getFlightNumber() const;
	const string getDestenation() const;
	const int getFlightTime() const;
	const int getFlightDistance() const;
	bool setFlightNumber(const int flightNumber);
	bool setDestenation(const string destenation);
	bool setFlightTime(const int flightTime);
	bool setFlightDistance(const int flightDistance);
	bool operator==(const CFlightInfo& other) const;
	bool operator!=(const CFlightInfo& other) const;
	const CFlightInfo& operator=(const CFlightInfo& other);
	operator int() const;
	


};

