#include "../scanner/Scanner.h"

#pragma once

class Parser
{
public:
    Parser(Scanner &scanner, std::shared_ptr<Error> errorPtr);
    void compile();

private:
    Scanner scanner;
    std::shared_ptr<Error> errorPtr;
};