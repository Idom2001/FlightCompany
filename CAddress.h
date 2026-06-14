#pragma once
#include <iostream>
#include <string>
using namespace std;
class CAddress
{
	friend ostream& operator<<(ostream& os, const CAddress& cAddress);
	friend istream& operator>>(istream& in, CAddress& cAddress);
private:
	string cityName;
	string streetName;
	int houseNumber;
public:
	CAddress() = delete;
	CAddress(const int houseNumber, const string streetName, const string cityName = "Tel Aviv");
	CAddress(const CAddress& other);
	~CAddress();
	const string getCityName() const;
	const string getStreetName() const;
	const int getHouseNumber() const;
	bool setCityName(const string cityName);
	bool setStreetName(const string streetName);
	bool setHouseNumber(const int houseNumber);
	bool updateAddress(const string cityName, const string streetName, const int houseNumber);
	bool isValidCityName(const string cityName) const;
	bool isValidStreetName(const string streetName) const;
	bool isValidHouseNumber(const int houseNumber) const;
	bool operator==(const CAddress& other) const;
	bool operator!=(const CAddress& other) const;
	string GetCurrentAddress() const;
	const CAddress& operator=(const CAddress& other);


};

