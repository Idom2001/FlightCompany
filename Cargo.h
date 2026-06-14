#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "CPlane.h"
using namespace std;


class Cargo: public CPlane
{
    friend ostream& operator<<(ostream& os, const Cargo& cargo);
    friend istream& operator>>(istream& in, Cargo& c);


private:
    float maxWeight;
    float maxVolume;
    float currentWeight;
    float currentVolume;
public:
    Cargo() = delete;
    Cargo(const string modelName, const int numOfChairs, const float maxWeight, const float maxVolume);
    Cargo(const string modelName, const int numOfChairs,const int serialNumber, const float maxWeight,
        const float maxVolume,const float currentWeight,const float currentVolume);
    Cargo(const Cargo& other);
    ~Cargo();
    const Cargo& operator=(const Cargo& other);
    void print(ostream& os)const;
    bool load(const float weight, const float volume);
    void boarding(const int minutes)const;
    float getMaxWeight() const;
    float getMaxVolume() const;
    float getCurrentWeight() const;
    float getCurrentVolume() const;
    Cargo* clone() const;


};

