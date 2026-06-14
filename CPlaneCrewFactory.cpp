#include <iostream>
#include <fstream>
#include "Pilot.h"
#include "Host.h"
#include "CFlight.h"
#include"Cargo.h"
#include "CPlaneCrewFactory.h"
#include "CCompStringException.h"

CCrewMember* CPlaneCrewFactory::GetCrewMemberFromFile(ifstream& inFile)
{
	int typeOfCrew;
	inFile >>  typeOfCrew;
	if (typeOfCrew)
	{
		Pilot* p = new Pilot("temp", true);
		if (!p)
		{
			return nullptr;
		}
		inFile >> *p;
		return p;
	}
	else
	{
		Host* h = new Host("temp", Host::REGULAR);
		if (!h)
		{
			return nullptr;
		}
		inFile >> *h;
		return h;
	}

}
CPlane* CPlaneCrewFactory::GetPlaneFromFile(ifstream& inFile)
{
	int typeOfPlane;
	inFile >> typeOfPlane;
	return CreatePlane(inFile, typeOfPlane);
}
CPlane* CPlaneCrewFactory::CreatePlane(ifstream& inFile, const int typeOfPlane)
{
	if (typeOfPlane)
	{
		Cargo* c = new Cargo("temp", 100, 100, 100, 100, 100, 100);
		if (!c)
		{
			return nullptr;
		}
		inFile >> *c;
		return c;
	}
	else
	{
		CPlane* p = new CPlane("temp", 100, 100);
		if (!p)
		{
			return nullptr;
		}
		inFile >> *p;
		return p;
	}
}
CPlane* CPlaneCrewFactory::GetPlaneFromFileFirst(ifstream& inFile)
{
	int typeOfPlane, endID;
	inFile >> typeOfPlane;
	inFile >> endID;
	CPlane::startId = endID;
	return CreatePlane(inFile,typeOfPlane);
}
 CFlight* CPlaneCrewFactory::GetFlightFromFile(ifstream& inFile)
{
	 string memberCount,line;
	 CFlight* f = new CFlight(CFlightInfo(10,"temp", 10,10));
	 if (!f)
	 {
		 return nullptr;
	 }
	 inFile >> *f;
	 getline(inFile, line);
	 getline(inFile, line);
	 for (int i = 0; i < stoi(line); i++)
	 {
		 CCrewMember* temp = GetCrewMemberFromFile(inFile);
		 *f + temp;
	 }
	 return f;
}
 void CPlaneCrewFactory::GetCompanyDataFromUser(CFlightCompany& comp)
 {
	 string name;
	 int numofmembers, numofplanes;
	 cout<< "enter company name number of members and number of planes" << endl;
	 cin >> name>> numofmembers>> numofplanes;
	 comp.setName(name);
	 comp.setNumOfMembers(numofmembers);
	 comp.setNumOfPlanes(numofplanes);
	 for (int i = 0; i < numofmembers; i++)
	 {
		 comp.addCrewMember(*GetCrewFromUser());
	 }
	 for (int i = 0; i < numofplanes; i++)
	 {
		 comp.addPlane(*GetPlaneFromUser());
	 }
	 
 }
 CPlane* CPlaneCrewFactory::GetPlaneFromUser()
 {
	 int chairs,type;
	 string name;
	 cout << "enter name and num of chairs" << endl;
	 cin >> name >> chairs;
	 cout << "enter 0 for plane or 1 for cargo" << endl;
	 cin >> type;
	 if (type == 0)
	 {
		 CPlane* plane = new CPlane(name, chairs);
		 if (!plane)
		 {
			 return nullptr;
		 }
		 return plane;
	 }
	 else if (type == 1)
	 {
		float maxW, maxV;
		cout << "enter max weight and max volum" << endl;
		cin >> maxW >> maxV;
		Cargo* c = new Cargo(name, chairs, maxW, maxV);
		if (!c)
		{
			return nullptr;
		}
		return c;
		 
	 }
	 throw CCompStringException("number should be 0 or 1");
		
	 
 }
 CCrewMember* CPlaneCrewFactory::GetCrewFromUser()
 {
	 int type, airTime;
	 string name;
	 cout << "enter 0 for host or 1 for pilot" << endl;
	 cin >> type;
	 cout << " enter worker name and air time" << endl;
	 cin >> name >> airTime;
	 if (type == 0)
	 {
		 int hostType;
		 cout << "enter 0 for regular 1 for snior or 2 for economist" << endl;
		 cin >> hostType;
		 Host* host = new Host(name, (Host::typeOfHost)hostType, airTime);
		 if (!host)
		 {
			 return nullptr;
		 }
		 return host;
	 }
	 if (type == 1)
	 {
		 bool isCapitan;
		 CAddress* address = setAddress();
		 cout << "if pilot is a capitan enter 1 else 0" << endl;
		 cin >> isCapitan;
		 Pilot* pilot = new Pilot(name, isCapitan, airTime, address);
		 if (!pilot)
		 {
			 return nullptr;
		 }
		 return pilot;
	 }
	 throw CCompStringException("number should be 0 or 1");
	 
 }
 PlaneType CPlaneCrewFactory::GetPlaneType(const CPlane* pPlane)
 {
	 if (typeid(*pPlane) == typeid(Cargo))
	 {
		 return eCargo;
	 }
	 else if (typeid(*pPlane) == typeid(CPlane))
	{
		return eRegular;
	}
	 throw CCompStringException("Unknown plane type");
 }
 CrewType CPlaneCrewFactory::GetCrewType(const CCrewMember* pCrew)
 {
	 if (typeid(*pCrew) == typeid(Host))
	 {
		 return eHost;
	 }
	 else if (typeid(*pCrew) == typeid(Pilot))
	 
	{
		return ePilot;
	}
	 throw CCompStringException("Unknown crew type");
	 
 }
 CAddress* CPlaneCrewFactory::setAddress()
 {
	 int houseNumber;

	 string streetName, cityName;

	 cout << "Enter house number and street name and city name: ";

	 cin >> houseNumber >> streetName>> cityName;

	 CAddress* address = new CAddress(houseNumber, streetName, cityName);
	 if (!address)
	 {
		 return nullptr;
	 }
	
	 return address;
 }

 
 void CPlaneCrewFactory::writeMemberToFile(const CCrewMember& member, ofstream& outFile)
 {
	 outFile << (int)GetCrewType(&member) << " " << member.getWorkerName() << " " << member.getAirTime() << " ";
	 if ((int)GetCrewType(&member) == 0)
	 {
		 const Host* temp = dynamic_cast<const Host*>(&member);
		 outFile << temp->getTypeOfHost()<< endl;
	 }
	 else
	 {
		 const Pilot* temp = dynamic_cast<const Pilot*>(&member);
		 if (!temp->GetAddress())
			 outFile << "0" << endl;
		 else
		 {
			 outFile << "1 " << temp->GetAddress()->GetCurrentAddress() << " " ;
		 }
		 outFile << temp->getIsCapitan() << endl;
		
	 }

  }
 void CPlaneCrewFactory::writePlaneToFile(const CPlane& plane, ofstream& outFile)
 {
	 outFile << (int)GetPlaneType(&plane) << " " << plane.getSerialNumber() << " " << plane.getModelName() << " " << plane.getNumOfChairs() << endl;;
	 if ((int)GetPlaneType(&plane) == 1)
	 {
		 const Cargo* temp = dynamic_cast<const Cargo*>(&plane);
		 outFile << temp->getMaxVolume() << " " << temp->getMaxWeight() << " " << temp->getCurrentVolume() << " " << temp->getCurrentWeight() << endl;
	 }

  }
 void  CPlaneCrewFactory::writeFlightToFile(const CFlight& flight, ofstream& outFile)
 {
	 outFile << flight.getFlightInfo().getDestenation() << " " << flight.getFlightInfo().getFlightNumber() << " " << flight.getFlightInfo().getFlightTime() <<" "<<
		 flight.getFlightInfo().getFlightDistance();
	 if (flight.getPlane())
	 {
		 outFile << " " << "1" << " " << flight.getPlane()->getSerialNumber() << endl;;
	 }
	 else
	 {
		 outFile << " " << "0";
	 }
	 outFile << flight.getNumOfMembers() << endl;
	 for (int i = 0; i < flight.getNumOfMembers(); i++)
	 {
		 writeMemberToFile(*flight.getElement(i), outFile);
	 }
 }
 void CPlaneCrewFactory::writeFirstPlaneToFile(const CPlane& plane, ofstream &outFile)
 {
	 outFile << (int)GetPlaneType(&plane) << " "<< plane.startId << " " << plane.getSerialNumber() << " " << plane.getModelName() << " " << plane.getNumOfChairs() << endl;;
	 if ((int)GetPlaneType(&plane) == 1)
	 {
		 const Cargo* temp = dynamic_cast<const Cargo*>(&plane);
		 outFile << temp->getMaxVolume() << " " << temp->getMaxWeight() << " " << temp->getCurrentVolume() << " " << temp->getCurrentWeight() << endl;
	 }
 }
