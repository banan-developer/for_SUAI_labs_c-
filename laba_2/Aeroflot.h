#pragma once

#include <iostream>
#include <string>

class AEROFLOT {
private:
    std::string destination;
    int flightNumber;
    std::string aircraftType;

public:
    // Конструкторы и деструктор
    AEROFLOT();
    AEROFLOT(std::string destination, int flightNumber,
        std::string aircraftType);
    AEROFLOT(const AEROFLOT& other);
    ~AEROFLOT();

    AEROFLOT& operator=(const AEROFLOT& other) = default;

    // Геттеры
    std::string getDestination() const;
    int getFlightNumber() const;
    std::string getAircraftType() const;

    // Сеттеры
    void setDestination(std::string destination);
    void setFlightNumber(int flightNumber);
    void setAircraftType(std::string aircraftType);

    // Перегрузка операторов
    friend std::ostream& operator<<(std::ostream& out,
        const AEROFLOT& flight);

    friend std::istream& operator>>(std::istream& in,
        AEROFLOT& flight);
};