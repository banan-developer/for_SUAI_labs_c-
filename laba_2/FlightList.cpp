#include "FlightList.h"
#include <stdexcept>
#include <utility>

using namespace std;

// Конструктор без параметров
FlightList::FlightList() : flights(nullptr), size(0) {
    cout << "Default constructor FlightList\n";
}

// Конструктор с параметром
FlightList::FlightList(const AEROFLOT& flight)
    : flights(new AEROFLOT[1]{ flight }), size(1) {

    cout << "Parameterized constructor FlightList\n";
}

// Конструктор копирования
FlightList::FlightList(const FlightList& other)
    : flights(nullptr), size(0) {

    FlightList temp;
    temp.size = other.size;

    if (temp.size > 0) {
        temp.flights = new AEROFLOT[temp.size];

        for (int i = 0; i < temp.size; i++) {
            temp.flights[i] = other.flights[i];
        }
    }

    swap(flights, temp.flights);
    swap(size, temp.size);

    cout << "Copy constructor FlightList\n";
}

// Деструктор
FlightList::~FlightList() {
    delete[] flights;

    cout << "Destructor FlightList\n";
}

// Оператор присваивания
FlightList& FlightList::operator=(const FlightList& other) {
    if (this != &other) {
        FlightList temp(other);

        swap(flights, temp.flights);
        swap(size, temp.size);
    }

    return *this;
}

// Получение размера массива
int FlightList::getSize() const {
    return size;
}

// Получение объекта по индексу
const AEROFLOT& FlightList::get(int index) const {
    if (index < 0 || index >= size) {
        throw out_of_range("Invalid index");
    }

    return flights[index];
}

// Добавление рейса на указанную позицию
void FlightList::insert(int index, const AEROFLOT& flight) {
    if (index < 0 || index > size) {
        throw out_of_range("Invalid insertion position");
    }

    AEROFLOT* newFlights = new AEROFLOT[size + 1];

    try {
        for (int i = 0; i < index; i++) {
            newFlights[i] = flights[i];
        }

        newFlights[index] = flight;

        for (int i = index; i < size; i++) {
            newFlights[i + 1] = flights[i];
        }
    }
    catch (...) {
        delete[] newFlights;
        throw;
    }

    delete[] flights;

    flights = newFlights;
    size++;
}

// Удаление рейса
void FlightList::remove(int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Invalid removal position");
    }

    AEROFLOT* newFlights =
        size > 1 ? new AEROFLOT[size - 1] : nullptr;

    try {
        for (int i = 0; i < index; i++) {
            newFlights[i] = flights[i];
        }

        for (int i = index + 1; i < size; i++) {
            newFlights[i - 1] = flights[i];
        }
    }
    catch (...) {
        delete[] newFlights;
        throw;
    }

    delete[] flights;

    flights = newFlights;
    size--;
}

void FlightList::sortByDestination() {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (flights[j].getDestination() >
                flights[j + 1].getDestination()) {

                swap(flights[j], flights[j + 1]);
            }
        }
    }
}

void FlightList::edit(int index, const AEROFLOT& flight) {
    if (index < 0 || index >= size) {
        throw out_of_range("Invalid edit position");
    }

    flights[index] = flight;
}

void FlightList::findByAircraftType(const string& type) const {
    bool found = false;

    for (int i = 0; i < size; i++) {
        if (flights[i].getAircraftType() == type) {
            cout << flights[i].getDestination() << " - "
                << flights[i].getFlightNumber() << '\n';

            found = true;
        }
    }

    if (!found) {
        cout << "No matching flights\n";
    }
}