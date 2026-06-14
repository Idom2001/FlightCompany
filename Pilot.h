#pragma once
#include "CAddress.h"
#include "CCrewMember.h"


class Pilot: public CCrewMember
{
	friend ostream& operator<<(ostream& os, const Pilot& host);
	friend istream& operator>>(istream& in, Pilot& p);

private:
	bool isCapitan;
	CAddress *address;
public:
	Pilot(const string workerName,const bool isCapitan, const int airTime = 0, const CAddress* adrress = nullptr);
	Pilot(const Pilot& pilot);
	Pilot() = delete;
	~Pilot();
	void PilotsToSimulator()const;
	void changeUniform()const;
	void print(ostream& os)const;
	const Pilot& operator=(const Pilot& other);
	bool operator==(const Pilot& other) const;
	virtual Pilot* clone() const;
	void boarding(const int airTime);
	const bool operator+=(const int airTime);
	CAddress* GetAddress()const;
	bool getIsCapitan()const;



};

