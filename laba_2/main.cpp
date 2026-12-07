#include "Aeroflot.h"
#include <stdexcept>

using namespace std;

int main() {
    try {
        AEROFLOT flight;

        cout << "Enter destination, flight number "
            << "and aircraft type (one per line):\n";

        if (!(cin >> flight)) {
            throw runtime_error("Input error");
        }

        AEROFLOT copy(flight);

        cout << copy;
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << '\n';
    }

    return 0;
}