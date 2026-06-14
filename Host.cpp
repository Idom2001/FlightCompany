#include "Host.h"


const string types[] = { "REGULAR", "SENIOR", "ECONOMIST" };
Host::Host(const string workerName,const typeOfHost type, const int airTime): CCrewMember(workerName, airTime),type(type)
{
}
Host::Host(const Host& other): CCrewMember(other),type(other.type)
{
}
Host::~Host()
{
}

void Host::holidayGift()const
{
	CCrewMember::holidayGift();
	cout << "I wasn’t expecting it"<<endl;
}
void Host::changeUniform()const
{
	cout << "I think the new uniform is very nice!" << endl;
}
ostream& operator<<(ostream& os, const Host& host)
{
	host.print(os);
	return os;
}
void Host::print(ostream& os) const
{
	os << "Host ";
	CCrewMember::print(os);
	os<<"type "<< types[type] << endl;
}
const Host& Host::operator=(const Host& other)
{
	if (this != &other)
	{
		CCrewMember::operator=(other);
		type = other.type;
	}
	return *this;
}
Host::typeOfHost Host::getTypeOfHost() const
{
	return type;
}
Host* Host::clone() const {
	return new Host(*this);
}
istream& operator>>(istream& in, Host& h)
{
	int intType;
	in >>  h.workerName >>  h.airTime  >> intType ;
	h.type = (Host::typeOfHost)intType;
	return in;
}