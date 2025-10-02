#include "csv_writer.h"
#include <iomanip>
#include <format>

CSVWritter::CSVWritter(string filename) {
    this->filename = filename;
    this->file.open(filename);
}

CSVWritter::~CSVWritter() {
    file.close();
}
void CSVWritter::writeWord(string word) {
    if (isWordFirst) {
        file << word;
        isWordFirst = false;
    } else {
        file << ", " << word;
    }
}

void CSVWritter::writeInt(int number) {
    this->writeWord(std::to_string(number));
}

void CSVWritter::setDoublePrecision(int precision) {
    this->doublePrecision = precision;
}

void CSVWritter::writeDouble(double number) {
    this->writeWord(std::format("{:.{}f}", number, this->doublePrecision));
}

void CSVWritter::endLine() {
    file << std::endl;
    isWordFirst = true;
}

// void CSVWritter::writeRow(const vector<string>& outputStrings) {
//     for (size_t i = 0; i < outputStrings.size(); ++i) {
//         file << outputStrings[i];
//         if (i < outputStrings.size() - 1) {
//             file << ", ";
//         }
//     }
//     file << std::endl;
// }