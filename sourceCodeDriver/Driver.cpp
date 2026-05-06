#include "Driver.h"
#include "iostream"
#include <fstream>
#include <sstream>
#include "../error/Error.h"

std::vector<char> Driver::inputChain;
char Driver::ch;
unsigned int Driver::line = 0;
unsigned int Driver::position = 0;
char Driver::chSpace = ' ';
char Driver::chTab = '\t';
char Driver::chEOL = '\n';
char Driver::chEOT = '\0';

Driver::Driver(std::shared_ptr<Error> errorPtr) : errorPtr(std::move(errorPtr)) {}

void Driver::resetText(char const *path) 
{
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        errorPtr->error("Не удалось открыть файл");
        return;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    
    std::string normalized;
    normalized.reserve(content.size());
    
    for (size_t i = 0; i < content.size(); i++) {
        if (content[i] == '\r')
        {
            if (i + 1 < content.size() && content[i + 1] == '\n') {
                normalized.push_back('\n');
                i++;
            }
            else {
                normalized.push_back('\n');
            }
        }
        else {
            normalized.push_back(content[i]);
        }
    }
    
    Driver::inputChain.assign(normalized.begin(), normalized.end());
    Driver::line = 1;
    Driver::position = 0;

    file.close();
}

void Driver::nextCh() 
{
    if (inputChain.begin() != inputChain.end()) 
    {
        Driver::ch = inputChain[0];
        inputChain.erase(inputChain.begin());
        Driver::position++;

        std::cout << Driver::ch;

        if (Driver::ch == '\n' or Driver::ch == '\r')
        {
            Driver::ch = chEOL;
            Driver::position = 0;
            Driver::line++;
        }
    } 
    else 
    {
        Driver::ch = chEOT;
    }

    return;
}

char Driver::peekCh(int dist)
{
    if (dist <= 0 || dist > (int)inputChain.size())
    {
        return chEOT;
    }
    return inputChain[dist - 1];
}