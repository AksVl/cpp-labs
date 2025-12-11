#pragma once

#include <string>
#include <fstream>

class CSVWritter {
private:
    std::string filename;
    std::ofstream file;
    int doublePrecision = 3;
    bool isWordFirst = true;
public:
    CSVWritter(std::string filename);
    ~CSVWritter();
    void writeWord(std::string word);
    void writeWord(size_t number);
    void writeWord(int number);
    void writeWord(double number);
    void setDoublePrecision(int precision);
    void endLine();
};