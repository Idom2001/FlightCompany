#pragma once
#include "CCrewMember.h"

class Host: public CCrewMember
{
	friend ostream& operator<<(ostream& os, const Host& host);
	friend istream& operator>>(istream& in, Host& h);

public:
	enum typeOfHost { REGULAR, SENIOR, ECONOMIST };
	Host(const string workerName, const typeOfHost type,const int airTime = 0);
	Host(const Host& other);
	Host() = delete;
	~Host();
	virtual void holidayGift()const;
	void changeUniform()const;
	void print(ostream& os)const;
	const Host& operator=(const Host& other);
	 typeOfHost getTypeOfHost() const;
	 virtual Host* clone() const;


private:
	typeOfHost type;
};

