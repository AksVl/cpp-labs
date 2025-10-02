#pragma once

#include "string"
#include "fstream"
#include "vector"

using std::string;
using std::ofstream;
using std::vector;

class CSVWritter {
private:
    string filename;
    ofstream file;
    int doublePrecision = 3;
    bool isWordFirst = true;
public:
    CSVWritter(string filename);
    ~CSVWritter();
    // void writeRow(const vector<string>& outputStrings);
    void writeWord(string word);
    void writeInt(int number);
    void setDoublePrecision(int precision);
    void writeDouble(double number);
    void endLine();
};
