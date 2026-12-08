#pragma once
#include "Aeroflot.h"

class FlightList {
private:
    AEROFLOT* flights;
    int size;

public:
    FlightList();
    explicit FlightList(const AEROFLOT& flight);
    FlightList(const FlightList& other);
    ~FlightList();

    FlightList& operator=(const FlightList& other);

    int getSize() const;
    const AEROFLOT& get(int index) const;

    void insert(int index, const AEROFLOT& flight);
    void remove(int index);
    void edit(int index, const AEROFLOT& flight);
    void sortByDestination();
    void findByAircraftType(const std::string& type) const;
};