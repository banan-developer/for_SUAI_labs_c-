#include "TextProcessor.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

using namespace std;

void printReversedSentences(const string& filename) {
    ifstream file(filename);

    if (!file) {
        throw runtime_error("Cannot open file");
    }

    string text;
    string line;

    while (getline(file, line)) {
        text += line + '\n';
    }

    if (file.bad()) {
        throw runtime_error("File read error");
    }

    istringstream stream(text);

    string sentences[3];
    string sentence;

    int count = 0;
    char ch;

    while (count < 3 && stream.get(ch)) {
        if (sentence.empty() &&
            isspace(static_cast<unsigned char>(ch))) {
            continue;
        }

        sentence += ch;

        if (ch == '.' || ch == '!' || ch == '?') {
            while (stream.peek() == '.' ||
                stream.peek() == '!' ||
                stream.peek() == '?') {

                stream.get(ch);
                sentence += ch;
            }

            sentences[count] = sentence;
            count++;
            sentence.clear();
        }
    }

    if (count != 3) {
        throw runtime_error(
            "The file must contain at least three complete sentences"
        );
    }

    for (int i = 2; i >= 0; i--) {
        cout << sentences[i] << '\n';
    }
}