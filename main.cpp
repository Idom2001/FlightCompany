#define _CRT_SECURE_NO_DEPRECATE

#include <iostream>

#include "CPlane.h"
#include "CFlightInfo.h"
#include "CcrewMember.h"
#include "CFlight.h"
#include "CFlightCompany.h"
#include "CAddress.h"
#include "Pilot.h"
#include "Cargo.h"
#include "Host.h"
#include "CFlightCompException.h"
#include "CPlaneCrewFactory.h"
#include "CCompFileException.h"
#include "CCompStringException.h"
#include "CCompLimitException.h"
using namespace std;

//const int CM_COUNT = 5;
//const int PLANE_COUNT = 4;
//const int FLIGHT_COUNT = 4;

int main()
{
	bool successFile = false;
	CFlightCompany* pDelta = NULL;
	try
	{

		pDelta = new CFlightCompany("Delta.txt", 0);
		cout << "This was in file " << endl;
		cout<<*pDelta;
		successFile = true;
	}
	catch (const CCompFileException& e) {
		e.show();
		if (pDelta) {
			delete pDelta;  
			pDelta = nullptr;
		}
		pDelta = new CFlightCompany("Delta");
	}
	catch (const CFlightCompException& e) {
		e.show();
		if (pDelta) {
			delete pDelta;
			pDelta = nullptr;
		}
		pDelta = new CFlightCompany("Delta");
	}

	//Checking some of the exception put try and catch for each section	
	try
	{
		CPlane p1("AirBus", -34);
		Cargo c1("Jumbo", 45, -560, 200);
		Cargo c2("Jumbo", 45, 560, -200);
		CFlightInfo f1(-23, "London", 120, 5000);
		CFlightInfo f2(23, "LondonVeryLong", 120, 5000);
		CFlightInfo f3(23, "London", -120, 5000);
		CFlightInfo f4(23, "London", 120, -5000);
		CCrewMember* pC1 = pDelta->GetCrewMember(-1);
	}
	catch (const CCompLimitException& e)
	{
		e.show();
	}
	catch (const CCompStringException& e)
	{
		e.show();
	}
	catch (const CFlightCompException& e)
	{
		e.show();
	}
	try
	{

		CCrewMember* pC2 = pDelta->GetCrewMember(0);
		(*pC2) += -4;
		CPlane p0 = (*pDelta)[9];

	}
	catch (const CCompLimitException& e)
	{
		e.show();
	}
	catch (const CCompStringException& e)
	{
		e.show();
	}
	catch (const CFlightCompException& e)
	{
		e.show();
	}
	//call a static function that get plane or customer from user.
		
	if (!successFile)
	{
		try
		{
			CPlaneCrewFactory::GetCompanyDataFromUser(*pDelta);
		}
		catch (const CCompLimitException& e)
		{
			e.show();
		}
		catch (const CCompStringException& e)
		{
			e.show();
		}
		catch (const CFlightCompException& e)
		{
			e.show();
		}
	}
	try
	{

		CFlightInfo Info(343, "Paris", 320, 5000);
		CFlight flight1(Info, &(*pDelta)[0]);
		pDelta->addFlight(flight1);
	}
	catch (const CCompLimitException& e)
	{
		e.show();
	}
	catch (const CCompStringException& e)
	{
		e.show();
	}
	catch (const CFlightCompException& e)
	{
		e.show();
	}
	try
	{
		CFlight* pF = pDelta->getFligthByNum(343);
		CCrewMember* pCmTemp;
		if (pF != NULL) {
			cout << "flight 343 was found " << endl;
			for (int i = 0; i < pDelta->getNumOfMembers(); i++) {
				pCmTemp = pDelta->GetCrewMember(i);
				*pF + pCmTemp;
			}
		}
	}
	catch (const CCompLimitException& e)
	{
		e.show();
	}
	catch (const CCompStringException& e)
	{
		e.show();
	}
	catch (const CFlightCompException& e)
	{
		e.show();
	}
	try
	{
		pDelta->writeCompanyToFile("Delta.txt");

	}
	catch (const CFlightCompException& e) {
		e.show();
	}


	delete pDelta;
	pDelta = nullptr;
	system("pause");
	return 0;
}