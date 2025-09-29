#include <fstream>
#include <iostream>
#include <string>
#include <map>

#include "file_reader.h"

int main(int argc, char *argv[]) { 
    FileReader fileReader(argv[1]);
    std::string word;
    std::map<std::string, std::size_t> wordsCounts;
    std::size_t totalCount = 0;
    while (fileReader.readNextWord(word)) {
        wordsCounts[word]++;
        totalCount++;
    }
    for (auto it = wordsCounts.begin(); it != wordsCounts.end(); it++) {
        std::cout << it->first << "   " << it->second << "   " << (double)it->second / (double)totalCount << std::endl;
    }
    fileReader.close();
    return 0; 
}