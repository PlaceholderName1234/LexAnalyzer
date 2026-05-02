#include "Parser.h"
#include "../sourceCodeDriver/Driver.h"
#include "../scanner/Scanner.h"
#include "../error/Error.h"

#include <string>
#include <algorithm>

Parser::Parser(Scanner &scanner, std::shared_ptr<Error> errorPtr) : 
    scanner(scanner), errorPtr(std::move(errorPtr)) {
    scanner.nextLex();
} 

void Parser::compile() 
{
    while (Scanner::lex != Scanner::Lex::EOT)
    {
        scanner.nextLex();
    }
}