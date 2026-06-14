#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
class CPlane
{
	friend void freePlanes(int & count, CPlane** planes);
	friend ostream& operator<<(ostream& os, const CPlane& cPlane);
	friend istream& operator>>(istream& in, CPlane& p);

protected:
	static int startId;
	int serialNumber;
	string modelName;
	int numOfChairs;
public:
	CPlane() = delete;
	CPlane(const string modelName, const int numOfChairs);
	CPlane(const string modelName, const int numOfChairs, int serialNumber);
	CPlane(const CPlane& other);
	~CPlane();
	const int getSerialNumber() const;
	const string getModelName() const;
	const int getNumOfChairs() const;
	bool setSerialNumber(const int serialNumber);
	bool setModelName(const string modelName);
	bool setNumOfChairs(const int numOfChairs);
	const CPlane& operator++();
	CPlane operator++(int);
	bool operator==(const CPlane& other) const;
	virtual const CPlane& operator=(const CPlane& other);
	virtual void print(ostream& os)const;
	virtual CPlane* clone() const;


	friend class CPlaneCrewFactory;
};

