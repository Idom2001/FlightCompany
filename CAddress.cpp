#include "CAddress.h"

CAddress::CAddress(const int houseNumber, const string streetName, const string cityName)
{
	if (!updateAddress(cityName, streetName, houseNumber))
	{
		cout << "error update address" << endl;
	}
}
CAddress::CAddress(const CAddress& other)
{
	updateAddress(other.cityName, other.streetName, other.houseNumber);
}
const string CAddress::getCityName() const
{
	return cityName;
}
const string CAddress::getStreetName() const
{
	return streetName;
}
const int CAddress::getHouseNumber() const
{
	return houseNumber;
}
bool CAddress::isValidCityName(const string cityName) const
{
	return !cityName.empty();
}
bool CAddress::isValidStreetName(const string streetName) const
{
	return !streetName.empty();
}
bool CAddress::isValidHouseNumber(const int houseNumber) const
{
	return houseNumber >= 0;
}
bool CAddress::setCityName(const string cityName)
{
	if (isValidCityName(cityName))
	{
		this->cityName = cityName;
		return true;
	}
	return false;
}
bool CAddress::setStreetName(const string streetName)
{
	if (isValidStreetName(streetName))
	{
		this->streetName = streetName;
		return true;
	}
	return false;
}

bool CAddress::setHouseNumber(const int houseNumber)
{
	if (isValidHouseNumber(houseNumber))
	{
		this->houseNumber = houseNumber;
		return true;
	}
	return false;
}
bool CAddress::updateAddress(const string cityName, const string streetName, const int houseNumber)
{
	if (isValidHouseNumber(houseNumber) && isValidStreetName(streetName) && isValidCityName(cityName))
	{
		setCityName(cityName);
		setStreetName(streetName);
		setHouseNumber(houseNumber);
		return true;
	}
	return false;
}

CAddress::~CAddress()
{}
ostream& operator<<(ostream& os, const CAddress& cAddress)
{
	

	os << cAddress.GetCurrentAddress() << endl;
	return os;
}

istream& operator>>(istream& in, CAddress& cAddress)
{
	int houseNumber;

	string streetName, cityName;

	in >> houseNumber  >> streetName  >>cityName ;

	cAddress.updateAddress(cityName, streetName, houseNumber);

	return in;
}
bool CAddress::operator==(const CAddress& other) const
{
	return other.houseNumber == houseNumber && other.streetName == streetName && other.cityName == cityName;
}

bool CAddress::operator!=(const CAddress& other) const
{
	return !(*this == other);
}

string CAddress::GetCurrentAddress() const
{
	return to_string(houseNumber) + " " + streetName + " " + cityName;
}
const CAddress& CAddress::operator=(const CAddress& other)
{
	if (this != &other)
	{
		cityName = other.cityName;
		streetName = other.streetName;
		houseNumber = other.houseNumber;
	}
	return *this;
}