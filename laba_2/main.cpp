#include "FlightList.h"
#include "TextProcessor.h"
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

void readFlight(AEROFLOT& flight) {
    cout << "Enter destination, flight number "
        << "and aircraft type (one per line):\n";

    if (!(cin >> flight)) {
        throw runtime_error("Input error");
    }
}

int main() {
    FlightList list;

    while (cin) {
        try {
            cout << "\n1. Add flight\n";
            cout << "2. Remove flight\n";
            cout << "3. Show flights\n";
            cout << "4. Edit flight\n";
            cout << "5. Find by aircraft type\n";
            cout << "6. Reverse sentences from file\n";
            cout << "0. Exit\n";
            cout << "Choice: ";

            int choice = readInt();

            if (choice == 0) {
                break;
            }

            switch (choice) {
            case 1: {
                cout << "Position before sorting (1-"
                    << list.getSize() + 1 << "): ";

                int pos = readInt();

                if (pos < 1 || pos > list.getSize() + 1) {
                    throw out_of_range("Invalid position");
                }

                AEROFLOT flight;
                readFlight(flight);

                list.insert(pos - 1, flight);
                list.sortByDestination();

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

            case 4: {
                cout << "Position to edit: ";

                int pos = readInt();

                if (pos < 1 || pos > list.getSize()) {
                    throw out_of_range("Invalid position");
                }

                AEROFLOT flight;
                readFlight(flight);

                list.edit(pos - 1, flight);
                list.sortByDestination();

                break;
            }

            case 5: {
                cout << "Aircraft type: ";

                string type;

                if (!getline(cin, type)) {
                    throw runtime_error("Input error");
                }

                list.findByAircraftType(type);

                break;
            }

            case 6: {
                cout << "File path: ";

                string filename;

                if (!getline(cin, filename)) {
                    throw runtime_error("Input error");
                }

                printReversedSentences(filename);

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