#include "CFlightCompany.h"
#include "Cargo.h"
#include "CCompLimitException.h"
#include "CCompStringException.h"
#include "CCompFileException.h"
#include "CPlaneCrewFactory.h"


CFlightCompany::CFlightCompany(const string companyName):numOfMembers(0), numOfFlights(0), numOfPlans(0)
{
	if (!setName(companyName))
	{
		cout << "error update name of company" << endl;
	}
	initArrs();
}
CFlightCompany::CFlightCompany(const string fileName, int num):numOfMembers(0), numOfFlights(0), numOfPlans(0)
{
	initArrs();
	ifstream inFile(fileName);
	if (!inFile)
	{
		throw CCompFileException(fileName);
	}
	getline(inFile, companyName);
	string line;
	getline(inFile, line);
	for (int i = 0; i < stoi(line); i++)
	{
		CCrewMember* temp = CPlaneCrewFactory::GetCrewMemberFromFile(inFile);
		addCrewMember(*temp);
		delete temp;
		temp = nullptr;
	}

	getline(inFile, line);
	getline(inFile, line);
	CPlane* temp;
	for (int i = 0; i < stoi(line); i++)
	{
		if (i == 0)
		{
			temp = CPlaneCrewFactory::GetPlaneFromFileFirst(inFile);
		}
		else
		{
			temp = CPlaneCrewFactory::GetPlaneFromFile(inFile);
		}
		addPlane(*temp);
		delete temp;
		temp = nullptr;
	}
	getline(inFile, line);
	getline(inFile, line);

	for (int i = 0; i < stoi(line); i++)
	{
		CFlight* temp = CPlaneCrewFactory::GetFlightFromFile(inFile);
		CPlane* newPlane = getPlaneById(temp->getPlane()->getSerialNumber());
		delete temp->getPlane();
		temp->setPlane(newPlane);
		addFlight(*temp);
		delete temp;
		temp = nullptr;
	}
	inFile.close();
}
void CFlightCompany::initArrs()
{
	for (int i = 0; i < MAX_CREWS; ++i)
	{
		members[i] = nullptr;
	}
	for (int i = 0; i < MAX_PLANES; ++i)
	{
		planes[i] = nullptr;
	}
	for (int i = 0; i < MAX_FLIGHT; ++i)
	{
		flights[i] = nullptr;
	}
}

CFlightCompany::~CFlightCompany()
{
	freeFlights(numOfFlights, flights);
	freeMembers(numOfMembers, members);
	freePlanes(numOfPlans, planes);
	numOfFlights = 0;
	numOfMembers = 0;
	numOfPlans = 0;
}
const string CFlightCompany::getCompanyName() const
{
	return companyName;
}

bool CFlightCompany::setName(const string companyName)
{
	if (!companyName.empty())
	{
		this->companyName = companyName;
		return true;
	}
	return false;
}
bool CFlightCompany::addCrewMember(const CCrewMember& crew) 
{
	if (numOfMembers >= MAX_CREWS)
	{
		throw CCompLimitException(MAX_CREW);
	}
	if (isMemberExistInFArr(crew.getWorkerName(), members, numOfMembers))
	{
		return false;
	}
	members[numOfMembers] = crew.clone();
	if (!members[numOfMembers])
	{
		freeMembers(numOfMembers, members);
		return false;
	}
	numOfMembers++;
	return true;
}
bool CFlightCompany::addPlane(const CPlane& plane)
{
	if (numOfPlans >= MAX_PLANES)
	{
		throw CCompLimitException(MAX_PLANES);
	}

	for (int i = 0; i < numOfPlans; i++)
	{
		if (*planes[i] == plane)
			return false;
	}

	const Cargo* cargoPtr = dynamic_cast<const Cargo*>(&plane);
	if (cargoPtr)
	{
		planes[numOfPlans] = new Cargo(*cargoPtr);
	}
	else
	{
		planes[numOfPlans] = new CPlane(plane);
	}

	if (!planes[numOfPlans])
	{
		freePlanes(numOfPlans, planes);
		return false;
	}

	numOfPlans++;
	return true;
}
bool CFlightCompany::addFlight(const CFlight& flight)
{
	if (numOfFlights >= MAX_FLIGHT)
	{
		throw CCompLimitException(MAX_FLIGHT);
	}
	CFlight * temp = getFlightByNumber(flight.getFlightNumber());
	if (temp)
	{
		return false;
	}
	flights[numOfFlights] = new CFlight(flight);
	if (!flights[numOfFlights])
	{
		freeFlights(numOfFlights, flights);
		return false;
	}
	numOfFlights++;
	return true;
}

CFlight* CFlightCompany::getFlightByNumber(const int number) const
{

	for (int i = 0; i < numOfFlights; i++)
	{
		if (flights[i]->getFlightNumber()==number)
		{
			return flights[i];
		}

	}
	return nullptr;
}
CCrewMember* CFlightCompany::GetCrewMember(const int index) const
{
	if (index  >= numOfMembers)
	{
		throw CCompLimitException(numOfMembers);
	}
	return members[index];
}
bool CFlightCompany::addCrewToFlight(const int index, const int flightNumber) 
{
	CFlight* flight = getFlightByNumber(flightNumber);
	CCrewMember* member = GetCrewMember(index);
	if (flight == nullptr || member== nullptr)
	{
		return false;
	}
	
	if (!((*flight) + member))
	{
		return false;
	}
	return true;
}

const CFlightCompany& CFlightCompany::operator=(const CFlightCompany& other)
{
	if (this != &other)
	{
		copyMembers(members, other.members, numOfMembers, other.numOfMembers);
		copyFlights(other);
		copyPlans(other);
		companyName = other.companyName;
		numOfMembers = other.numOfMembers;
		numOfPlans = other.numOfPlans;
		numOfFlights = other.numOfFlights;
	}
	return *this;
}

ostream& operator<<(ostream& os, const CFlightCompany& cCompany)
{
	if (cCompany.companyName.empty())
	{
		throw CCompStringException("the flight company does not have a name");
	}
	os << "company name = " << cCompany.companyName << endl << "There are " << cCompany.numOfMembers << " Crew members" << endl;
	for (int i = 0; i < cCompany.numOfMembers; i++)
	{
		cCompany.members[i]->print(cout);
	
	}
	os << "There are " << cCompany.numOfPlans << " plans" << endl;
	for (int i = 0; i < cCompany.numOfPlans; i++)
	{
		cCompany.planes[i]->print(cout);
		
	}
		os << "There are " << cCompany.numOfFlights << " flights" << endl;
		for (int i = 0; i < cCompany.numOfFlights; i++)
		{
			os << *cCompany.flights[i];
		}
		return os;
	
}

void CFlightCompany::copyFlights(const CFlightCompany& other)
{
	freeFlights(numOfFlights, flights);
	for (int i = 0; i < other.numOfFlights; i++)
	{
		flights[i] = new CFlight(*other.flights[i]);
		if (!flights[i])
		{
			freeFlights(i, flights);
			return;
		}
	}
}
void CFlightCompany::copyPlans(const CFlightCompany& other)
{
	freePlanes(numOfPlans, planes);
	for (int i = 0; i < other.numOfPlans; i++)
	{
		planes[i] = new CPlane(*other.planes[i]);
		if (!planes[i])
		{
			freePlanes(i, planes);
			return;
		}
	}
}
const int CFlightCompany::getCargoCount()const
{
	int counter = 0;
	for (int i = 0; i < numOfPlans; i++)
	{
		 Cargo * temp = dynamic_cast<Cargo*>(planes[i]);
		 if (temp)
		 {
			 counter++;
		 }
	}
	return counter;
}
void CFlightCompany::PilotsToSimulator()const
{
	for (int i = 0; i < numOfMembers; i++)
	{
		Pilot* temp = dynamic_cast<Pilot*>(members[i]);
		if (temp)
		{
			temp->PilotsToSimulator();
		}
	}
}
void CFlightCompany::holidayGift() const
{

	for (int i = 0; i < numOfMembers; i++)
	{
		Host* temp = dynamic_cast<Host*>(members[i]);
		if (temp)
		{
			temp->holidayGift();
		}
		else {
			Pilot* temp = dynamic_cast<Pilot*>(members[i]);
			if (temp)
			{
				temp->holidayGift();
			}
		}
	}
}
void CFlightCompany::changeUniform() const
{
	for (int i = 0; i < numOfMembers; i++)
	{
		Host* temp = dynamic_cast<Host*>(members[i]);
		if (temp)
		{
			temp->changeUniform();
		}
		else
		{
			Pilot* temp = dynamic_cast<Pilot*>(members[i]);
			if (temp)
			{
				temp->changeUniform();
			}
		}
	}
}	
CFlight* CFlightCompany::getFligthByNum(const int flightNum) const
{
	for (int i = 0; i < numOfFlights; i++)
	{
		if (flights[i]->getFlightNumber() == flightNum) 
		{
			return flights[i];
		}
	}
	return nullptr;
}

bool CFlightCompany::takeOff(int flightNum)
{
	CFlight* flight = getFligthByNum(flightNum);
	if (flight == nullptr|| flight->getPlane() == nullptr)
	{
		throw CCompStringException("flight not found");
	}

	Cargo* temp = dynamic_cast<Cargo*>(flight->getPlane());

	if (temp )
	{
		temp->boarding(flight->getFlightTime());
		if (flight->getPilotCount()==0) 
		{
			throw CCompStringException("there is no pilot for the flight");
		}
	}

	else if(flight->getPilotCount() != 1 || flight->getSeniorHostCount() > 1)
	{
		throw CCompStringException("amount of crew members not valid");
	}
	boarding(*flight);
	
	
	return true;
}
void CFlightCompany::boarding(CFlight &flight) const
{
	for (int i = 0; i < flight.getNumOfMembers(); i++)
	{
		Host* temp = dynamic_cast<Host*>(flight.getElement(i));
		if (temp)
		{
			temp->boarding(flight.getFlightTime());
		}
		else
		{
			Pilot* temp = dynamic_cast<Pilot*>(flight.getElement(i));
			temp->boarding(flight.getFlightTime());
		}
	}
}
 CPlane& CFlightCompany::operator[](const int index)const
{
	if (index < 0 || index >= numOfPlans) {
		throw CCompLimitException(numOfPlans);
	}
	return *planes[index];
}
void CFlightCompany::setNumOfMembers(const int num)
{
	this->numOfMembers = num;
}
void CFlightCompany::setNumOfPlanes(const int num)
{
	this->numOfPlans = num;
}
void CFlightCompany::writeCompanyToFile(const string fileName)const
{
	ofstream outFile(fileName, ios::trunc);
	if (!outFile)
	{
		throw CCompFileException(fileName);
	}
	outFile << companyName << endl;
	outFile << numOfMembers << endl;
	for (int i = 0; i < numOfMembers; i++)
	{
		CPlaneCrewFactory::writeMemberToFile(*members[i], outFile);
	}
	outFile << numOfPlans << endl;
	for (int i = 0; i < numOfPlans; i++)
	{
		if (i == 0)
		{
			CPlaneCrewFactory::writeFirstPlaneToFile(*planes[i], outFile);
		}
		else
		{
			CPlaneCrewFactory::writePlaneToFile(*planes[i], outFile);

		}
	}

	outFile << numOfFlights << endl;
	for (int i = 0; i < numOfFlights; i++)
	{
		CPlaneCrewFactory::writeFlightToFile(*flights[i], outFile);
	}
	outFile.close();

}
int CFlightCompany::getNumOfMembers()const
{
	return numOfMembers;
}
CPlane* CFlightCompany::getPlaneById(const int id)const
{
	for (int i = 0; i < numOfPlans; i++)
	{
		if (planes[i]->getSerialNumber())
		{
			return planes[i];
		}
	}
	return nullptr;
}

