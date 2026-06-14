#include "Cargo.h"
#include "CCompStringException.h"

Cargo::Cargo(const string modelName, const int numOfChairs, const float maxWeight, const float maxVolume):
	CPlane(modelName, numOfChairs), currentWeight(0), currentVolume(0)
{
	
	if (maxWeight <= 0) {
		throw CCompStringException("Max weight must be greater than zero.");
	}
	this->maxWeight = maxWeight;
	
	
	if (maxVolume <= 0) {
		throw CCompStringException("Max volume must be greater than zero.");
	}
	this->maxVolume = maxVolume;
	

}
Cargo::Cargo(const string modelName, const int numOfChairs, const int serialNumber, const float maxWeight,
	const float maxVolume, const float currentWeight, const float currentVolume) :CPlane(modelName, numOfChairs, serialNumber), maxVolume(maxVolume),
	maxWeight(maxWeight), currentVolume(currentVolume), currentWeight(currentWeight)
{

}
Cargo::Cargo(const Cargo& other):CPlane(other), maxWeight(other.maxWeight), maxVolume(other.maxVolume), currentWeight(other.currentWeight), currentVolume(other.currentVolume)
{
	this->serialNumber = other.serialNumber;
}
Cargo::~Cargo()
{
}
const Cargo& Cargo::operator=(const Cargo& other)
{
	if (this != &other)
	{
		CPlane::operator=(other);
		this->maxWeight=other.maxWeight;
		this->maxVolume = other.maxVolume;
		this->currentWeight = other.currentWeight;
		this->currentVolume = other.currentVolume;
	}
	return *this;
}
void Cargo::print(ostream& os) const
{
	CPlane::print(os);
	os << "maxWeight " << maxWeight << " maxVolume " << maxVolume << " currentWeight " << currentWeight << " currentVolume " << currentVolume << endl;

}
ostream& operator<<(ostream& os, const Cargo& cargo)
{
	cargo.print(os);
	return os;
}
bool Cargo::load(const float weight, const float volume)
{
	if (this->currentWeight + weight > maxWeight && this->currentVolume + volume > maxVolume)
	{
		return false;
	}
	this->currentWeight += weight;
	this->currentVolume += volume;
	return true;
}
void Cargo::boarding(const int minutes)const
{
	if (minutes <= 0) {
		throw CCompStringException("minutes should be positive number.");
	}
	cout << "Need to add "<<minutes <<" to my log book";
}
istream& operator>>(istream& in, Cargo& c)
{
	in  >> c.serialNumber  >> c.modelName  >> c.numOfChairs ;
	in>> c.maxVolume>>  c.maxWeight>>  c.currentVolume>> c.currentWeight;
	return in;
}

float Cargo::getMaxWeight() const
{
	return maxWeight;
}

float Cargo::getMaxVolume() const 
{
	return maxVolume;
}

float Cargo::getCurrentWeight() const
{
	return currentWeight;
}

float Cargo::getCurrentVolume() const 
{
	return currentVolume;
}
Cargo* Cargo::clone() const 
{
	return new Cargo(*this);  
}
