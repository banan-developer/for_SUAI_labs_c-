#include "FlightList.h"
#include <sstream>
#include <stdexcept>

using namespace std;

int readInt() {
    string line;

    if (!getline(cin, line)) {
        throw runtime_error("Input error");
    }

    istringstream parser(line);

    int value;
    char extra;

    if (!(parser >> value) || (parser >> extra)) {
        throw invalid_argument("Enter an integer");
    }

    return value;
}

int main() {
    FlightList list;

    while (cin) {
        try {
            cout << "\n1. Add flight\n";
            cout << "2. Remove flight\n";
            cout << "3. Show flights\n";
            cout << "0. Exit\n";
            cout << "Choice: ";

            int choice = readInt();

            if (choice == 0) {
                break;
            }

            switch (choice) {
            case 1: {
                cout << "Position (1-"
                    << list.getSize() + 1 << "): ";

                int pos = readInt();

                if (pos < 1 || pos > list.getSize() + 1) {
                    throw out_of_range("Invalid position");
                }

                AEROFLOT flight;

                cout << "Enter destination, flight number "
                    << "and aircraft type (one per line):\n";

                if (!(cin >> flight)) {
                    throw runtime_error("Input error");
                }

                list.insert(pos - 1, flight);
                break;
            }

            case 2: {
                cout << "Position to remove: ";

                int pos = readInt();

                if (pos < 1 || pos > list.getSize()) {
                    throw out_of_range("Invalid position");
                }

                list.remove(pos - 1);
                break;
            }

            case 3: {
                if (list.getSize() == 0) {
                    cout << "No flights\n";
                }

                for (int i = 0; i < list.getSize(); i++) {
                    cout << "\nFlight " << i + 1 << ":\n";
                    cout << list.get(i);
                }

                break;
            }

            default:
                cout << "Unknown option\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }

    return 0;
}