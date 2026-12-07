#include "Aeroflot.h"
#include <stdexcept>
#include <sstream>

using namespace std;

// Конструктор без параметров
AEROFLOT::AEROFLOT() {
    flightNumber = 0;
    cout << "Default constructor AEROFLOT\n";
}

// Конструктор с параметрами
AEROFLOT::AEROFLOT(string destination, int flightNumber,
    string aircraftType) {
    setDestination(destination);
    setFlightNumber(flightNumber);
    setAircraftType(aircraftType);

    cout << "Parameterized constructor AEROFLOT\n";
}

// Конструктор копирования
AEROFLOT::AEROFLOT(const AEROFLOT& other) {
    destination = other.destination;
    flightNumber = other.flightNumber;
    aircraftType = other.aircraftType;

    cout << "Copy constructor AEROFLOT\n";
}

// Деструктор
AEROFLOT::~AEROFLOT() {
    cout << "Destructor AEROFLOT\n";
}

// Геттеры
string AEROFLOT::getDestination() const {
    return destination;
}

int AEROFLOT::getFlightNumber() const {
    return flightNumber;
}

string AEROFLOT::getAircraftType() const {
    return aircraftType;
}

// Сеттеры
void AEROFLOT::setDestination(string destination) {
    if (destination.empty()) {
        throw invalid_argument("Empty destination");
    }

    this->destination = destination;
}

void AEROFLOT::setFlightNumber(int flightNumber) {
    if (flightNumber <= 0) {
        throw invalid_argument("Invalid flight number");
    }

    this->flightNumber = flightNumber;
}

void AEROFLOT::setAircraftType(string aircraftType) {
    if (aircraftType.empty()) {
        throw invalid_argument("Empty aircraft type");
    }

    this->aircraftType = aircraftType;
}

// Перегрузка оператора вывода
ostream& operator<<(ostream& out, const AEROFLOT& flight) {
    out << "Destination: " << flight.destination << '\n'
        << "Flight number: " << flight.flightNumber << '\n'
        << "Aircraft type: " << flight.aircraftType << '\n';

    return out;
}

// Перегрузка оператора ввода
istream& operator>>(istream& in, AEROFLOT& flight) {
    string destination, number, aircraftType;

    if (!getline(in, destination) ||
        !getline(in, number) ||
        !getline(in, aircraftType)) {
        return in;
    }

    istringstream parser(number);

    int flightNumber;
    char extra;

    if (!(parser >> flightNumber) || (parser >> extra)) {
        throw invalid_argument("Flight number must be an integer");
    }

    AEROFLOT temp(destination, flightNumber, aircraftType);
    flight = temp;

    return in;
}