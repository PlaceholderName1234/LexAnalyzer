#include "Scanner.h"
#include <string>
#include "../sourceCodeDriver/Driver.h"
#include "../error/Error.h"
#include <cctype>
#include <iomanip>
#include <algorithm>

Scanner::Lex Scanner::lex = Scanner::Lex::NONE;
std::string Scanner::nameValue = "";
unsigned int Scanner::lexPosition = 0;
unsigned int Scanner::lexLine = 0;
std::string Scanner::currentFilename = "";

int Scanner::totalLexemes = 0;
std::unordered_map<Scanner::Lex, int> Scanner::lexemeCount;
std::vector<Scanner::IdentifierInfo> Scanner::identifiers;

Scanner::Scanner(Driver &driver, std::shared_ptr<Error> errorPtr) : 
    driver(driver), errorPtr(std::move(errorPtr)) {
    driver.nextCh();
} 

void Scanner::nextLex(){
    while (
        Driver::ch == Driver::chSpace ||
        Driver::ch == Driver::chTab ||
        Driver::ch == Driver::chEOL
    )
    {
        driver.nextCh();
    }
    
    while (Driver::ch == Driver::chEOL)
    {
        Driver::line++;
        driver.nextCh();
    }

    Scanner::lexPosition = Driver::position;
    Scanner::lexLine = Driver::line;

    if (
        (Driver::ch >= 'A' && Driver::ch <= 'Z') ||
        (Driver::ch >= 'a' && Driver::ch <= 'z') ||
        Driver::ch == '_'
    ){
        scanName();
        totalLexemes++;
        lexemeCount[lex]++;
    }
    else if (Driver::ch >= '0' && Driver::ch <= '9') {
        scanNum();
        totalLexemes++;
        lexemeCount[lex]++;
        return;
    }
    else if (Driver::ch == '"' || Driver::ch == '\'') {
        scanString();
        totalLexemes++;
        lexemeCount[lex]++;
        return;
    }
    else if (Driver::ch == '[') {
        if (driver.peekCh() == '[' || driver.peekCh() == '=') {
            scanLongString();
            totalLexemes++;
            lexemeCount[lex]++;
            return;
        } else {
            lex = Lex::LBRACK;
            totalLexemes++;
            lexemeCount[lex]++;
            driver.nextCh();
            return;
        }
    }
    else if (Driver::ch == '-') {
        if (driver.peekCh() == '-') {
            driver.nextCh();
            driver.nextCh();
            
            if (Driver::ch == '[') {
                char next = driver.peekCh();
                if (next == '[' || next == '=') {
                    skipLongComment();
                    nextLex();
                    return;
                }
            }
            
            skipShortComment();
            nextLex();
            return;
        }
        else{
            lex = Lex::MINUS;
            totalLexemes++;
            lexemeCount[lex]++;
            driver.nextCh();
            return;
        }
    }
    else if (Driver::ch == '+') {
        lex = Lex::PLUS;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '*') {
        lex = Lex::MULT;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '/') {
        driver.nextCh();
        if (Driver::ch == '/') {
            lex = Lex::FLOOR_DIV;
            driver.nextCh();
        }
        else{
            lex = Lex::DIV;
        }
        totalLexemes++;
        lexemeCount[lex]++;
        return;
    }
    else if (Driver::ch == '%') {
        lex = Lex::MOD;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '^') {
        lex = Lex::POWER;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '#') {
        lex = Lex::HASH;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
        return;
    }
    else if (Driver::ch == '&') {
        lex = Lex::BIT_AND;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
        return;
    }
    else if (Driver::ch == '|') {
        lex = Lex::BIT_OR;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
        return;
    }
    else if (Driver::ch == '~') {
        driver.nextCh();
        if (Driver::ch == '=') {
            lex = Lex::NE;
            driver.nextCh();
        }
        else{
            lex = Lex::BIT_XOR;
        }
        totalLexemes++;
        lexemeCount[lex]++;
        return;
    }
    else if (Driver::ch == '=') {
        driver.nextCh();
        if (Driver::ch == '=') {
            lex = Lex::EQ;
            driver.nextCh();
        }
        else{
            lex = Lex::ASS;
        }
        totalLexemes++;
        lexemeCount[lex]++;
    }
    else if (Driver::ch == '~') {
        driver.nextCh();
        if (Driver::ch == '=') {
            lex = Lex::NE;
            driver.nextCh();
        }

        totalLexemes++;
        lexemeCount[lex]++;
    }
    else if (Driver::ch == '<') {
        driver.nextCh();
        if (Driver::ch == '<') {
            lex = Lex::BIT_SHL;
            driver.nextCh();
        }
        else if (Driver::ch == '=') {
            lex = Lex::LE;
            driver.nextCh();
        }
        else{
            lex = Lex::LT;
        }
        totalLexemes++;
        lexemeCount[lex]++;
        return;
    }
    else if (Driver::ch == '>') {
        driver.nextCh();
        if (Driver::ch == '>') {
            lex = Lex::BIT_SHR;
            driver.nextCh();
        }
        else if (Driver::ch == '=') {
            lex = Lex::GE;
            driver.nextCh();
        }
        else {
            lex = Lex::GT;
        }
        totalLexemes++;
        lexemeCount[lex]++;
        return;
    }
    else if (Driver::ch == '.') {
        driver.nextCh();
        if (Driver::ch == '.') {
            driver.nextCh();
            if (Driver::ch == '.') {
                lex = Lex::ELLIPSIS;
                driver.nextCh();
            }
            else {
                lex = Lex::CONCAT;
            }
        }
        else{
            lex = Lex::DOT;
        }
        totalLexemes++;
        lexemeCount[lex]++;
    }
    else if (Driver::ch == ':') {
        driver.nextCh();
        if (Driver::ch == ':') {
            lex = Lex::LABEL;
            driver.nextCh();
        }
        else{
            lex = Lex::COLON;
        }
        totalLexemes++;
        lexemeCount[lex]++;
    }
    else if (Driver::ch == ';') {
        lex = Lex::SEMI;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == ',') {
        lex = Lex::COMMA;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '(') {
        lex = Lex::LPAR;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == ')') {
        lex = Lex::RPAR;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '{') {
        lex = Lex::LBRACE;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '}') {
        lex = Lex::RBRACE;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == '[') {
        lex = Lex::LBRACK;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == ']') {
        lex = Lex::RBRACK;
        totalLexemes++;
        lexemeCount[lex]++;
        driver.nextCh();
    }
    else if (Driver::ch == Driver::chEOT) {
        lex = Lex::EOT;
        return;
    }
    else {
        errorPtr->lexError("Недопустимый символ");
    }
}

void Scanner::scanName() {
    Scanner::nameValue = "";

    while (
        (Driver::ch >= 'A' && Driver::ch <= 'Z') ||
        (Driver::ch >= 'a' && Driver::ch <= 'z') ||
        (Driver::ch >= '0' && Driver::ch <= '9') ||
        Driver::ch == '_'
    ){
        Scanner::nameValue.push_back(Driver::ch);
        driver.nextCh();
    }

    auto it = lexTable.find(Scanner::nameValue);
    if (it != lexTable.end()){
        Scanner::lex = it->second;
    }
    else {
        Scanner::lex = Lex::NAME;
        
        IdentifierInfo info;
        info.name = Scanner::nameValue;
        info.filename = currentFilename;
        info.line = Scanner::lexLine;
        
        identifiers.push_back(info);
    }
}

void Scanner::scanNum() {
    if (Driver::ch == '0' && (driver.peekCh() == 'x' || driver.peekCh() == 'X')) {
        char afterX = driver.peekCh(2);
        bool hasHexDigits = ((afterX >= '0' && afterX <= '9') ||
                             (afterX >= 'A' && afterX <= 'F') ||
                             (afterX >= 'a' && afterX <= 'f'));
        
        if (!hasHexDigits) {
            driver.nextCh();
            Scanner::lex = Lex::NUM;
            return;
        }

        driver.nextCh();
        driver.nextCh();
        
        while ((Driver::ch >= '0' && Driver::ch <= '9') ||
               (Driver::ch >= 'A' && Driver::ch <= 'F') ||
               (Driver::ch >= 'a' && Driver::ch <= 'f'))
        {
            driver.nextCh();
        }
        
        if (Driver::ch == '.' && 
            ((driver.peekCh() >= '0' && driver.peekCh() <= '9') ||
             (driver.peekCh() >= 'A' && driver.peekCh() <= 'F') ||
             (driver.peekCh() >= 'a' && driver.peekCh() <= 'f')))
        {
            driver.nextCh();
            while ((Driver::ch >= '0' && Driver::ch <= '9') ||
                   (Driver::ch >= 'A' && Driver::ch <= 'F') ||
                   (Driver::ch >= 'a' && Driver::ch <= 'f'))
            {
                driver.nextCh();
            }
        }
        
        if (Driver::ch == 'p' || Driver::ch == 'P') {
            char next1 = driver.peekCh();
            if (next1 >= '0' && next1 <= '9'){
                driver.nextCh();
                while (Driver::ch >= '0' && Driver::ch <= '9')
                {
                    driver.nextCh();
                }
            }
            else if ((next1 == '+' || next1 == '-') && 
                     driver.peekCh(2) >= '0' && driver.peekCh(2) <= '9')
            {
                driver.nextCh();
                driver.nextCh();
                while (Driver::ch >= '0' && Driver::ch <= '9')
                {
                    driver.nextCh();
                }
            }
        }

        Scanner::lex = Lex::NUM;
        return;
    }
    
    while (Driver::ch >= '0' && Driver::ch <= '9') {
        driver.nextCh();
    }
    
    if (Driver::ch == '.' && driver.peekCh() >= '0' && driver.peekCh() <= '9') {
        driver.nextCh();
        while (Driver::ch >= '0' && Driver::ch <= '9'){
            driver.nextCh();
        }
    }
    
    if (Driver::ch == 'e' || Driver::ch == 'E') {
        char next1 = driver.peekCh();
        if (next1 >= '0' && next1 <= '9'){
            driver.nextCh();
            while (Driver::ch >= '0' && Driver::ch <= '9') {
                driver.nextCh();
            }
        }
        else if ((next1 == '+' || next1 == '-') && 
                 driver.peekCh(2) >= '0' && driver.peekCh(2) <= '9')
        {
            driver.nextCh();
            driver.nextCh();
            while (Driver::ch >= '0' && Driver::ch <= '9')
            {
                driver.nextCh();
            }
        }
    }
    
    Scanner::lex = Lex::NUM;
}

void Scanner::skipShortComment() {
    while (Driver::ch != Driver::chEOL && Driver::ch != Driver::chEOT){
        driver.nextCh();
    }
}

void Scanner::scanString()
{
    if (Driver::ch == '[') {
        char next = driver.peekCh();
        if (next == '[' || next == '=') {
            scanLongString();
            totalLexemes++;
            lexemeCount[lex]++;
            return;
        }
    }
    
    char quote = Driver::ch;
    driver.nextCh();

    while (Driver::ch != quote && Driver::ch != Driver::chEOL && Driver::ch != Driver::chEOT) {  
        char temp = driver.peekCh();
        if (temp == Driver::chEOL || temp == Driver::chEOT) {
            errorPtr->lexError("Незакрытая строка");
        }
        if (Driver::ch == '\\') {
            driver.nextCh();
        }
        driver.nextCh();
    }
    
    driver.nextCh();
    Scanner::lex = Lex::STRING;
}

void Scanner::skipLongComment() {
    driver.nextCh();
    int level = 0;
    while (Driver::ch == '=') {
        level++;
        driver.nextCh();
    }
    
    if (Driver::ch == '['){
        driver.nextCh();
    }
    
    while (Driver::ch != Driver::chEOT) {
        if (Driver::ch == ']'){
            driver.nextCh();
            int equalCount = 0;
            
            while (Driver::ch == '=') {
                equalCount++;
                driver.nextCh();
            }
            
            if (Driver::ch == ']' && equalCount == level) {
                driver.nextCh();
                return;
            }
        }
        else if (Driver::ch == '\n'){
            Driver::line++;
            driver.nextCh();
        }
        else {
            driver.nextCh();
        }
    }

    std::cout << std::endl;
    errorPtr->lexError("Незакрытый длинный комментарий");
}

void Scanner::scanLongString()
{
    int level = getLongBracketLevel();
    
    while (Driver::ch != Driver::chEOT) {
        if (Driver::ch == ']') {
            driver.nextCh();
            
            int i;
            for (i = 0; i < level; i++) {
                if (Driver::ch != '=') {
                    break;
                }
                driver.nextCh();
            }
            
            if (i == level && Driver::ch == ']') {
                driver.nextCh();
                Scanner::lex = Lex::STRING;
                return;
            }
        } else if (Driver::ch == '\n') {
            Driver::line++;
            driver.nextCh();
        } else {
            driver.nextCh();
        }
    }

    std::cout << std::endl;
    errorPtr->lexError("Незакрытая длинная строка");
}

int Scanner::getLongBracketLevel() {
    if (Driver::ch != '[') {
        return -1;
    }
    
    driver.nextCh();
    int level = 0;
    
    while (Driver::ch == '=') {
        level++;
        driver.nextCh();
    }
    
    if (Driver::ch == '[') {
        driver.nextCh();
        return level;
    }
    
    return -1;
}

void Scanner::printStatistics() {
    std::cout << "\n\nОбщее количество лексем: " << totalLexemes << "\n\n";
    std::cout << "Частота лексем:\n";
    
    std::vector<std::pair<Scanner::Lex, std::string>> lexTypes = {
        {Lex::NAME, "IDENTIFIER"},
        {Lex::NUM, "NUMBER"},
        {Lex::STRING, "STRING"},
        {Lex::AND, "AND"},
        {Lex::BREAK, "BREAK"},
        {Lex::DO, "DO"},
        {Lex::ELSE, "ELSE"},
        {Lex::ELSEIF, "ELSEIF"},
        {Lex::END, "END"},
        {Lex::FALSE, "FALSE"},
        {Lex::FOR, "FOR"},
        {Lex::FUNCTION, "FUNCTION"},
        {Lex::GOTO, "GOTO"},
        {Lex::IF, "IF"},
        {Lex::IN, "IN"},
        {Lex::LOCAL, "LOCAL"},
        {Lex::GLOBAL, "GLOBAL"},
        {Lex::NIL, "NIL"},
        {Lex::NOT, "NOT"},
        {Lex::OR, "OR"},
        {Lex::REPEAT, "REPEAT"},
        {Lex::RETURN, "RETURN"},
        {Lex::THEN, "THEN"},
        {Lex::TRUE, "TRUE"},
        {Lex::UNTIL, "UNTIL"},
        {Lex::WHILE, "WHILE"},
        {Lex::PLUS, "PLUS"},
        {Lex::MINUS, "MINUS"},
        {Lex::MULT, "MULT"},
        {Lex::DIV, "DIV"},
        {Lex::MOD, "MOD"},
        {Lex::POWER, "POWER"},
        {Lex::HASH, "HASH"},
        {Lex::BIT_AND, "BIT_AND"},
        {Lex::BIT_OR, "BIT_OR"},
        {Lex::BIT_XOR, "BIT_XOR"},
        {Lex::BIT_SHL, "BIT_SHL"},
        {Lex::BIT_SHR, "BIT_SHR"},
        {Lex::FLOOR_DIV, "FLOOR_DIV"},
        {Lex::EQ, "EQ"},
        {Lex::NE, "NE"},
        {Lex::LT, "LT"},
        {Lex::LE, "LE"},
        {Lex::GT, "GT"},
        {Lex::GE, "GE"},
        {Lex::ASS, "ASS"},
        {Lex::LPAR, "LPAR"},
        {Lex::RPAR, "RPAR"},
        {Lex::LBRACE, "LBRACE"},
        {Lex::RBRACE, "RBRACE"},
        {Lex::LBRACK, "LBRACK"},
        {Lex::RBRACK, "RBRACK"},
        {Lex::SEMI, "SEMI"},
        {Lex::COLON, "COLON"},
        {Lex::COMMA, "COMMA"},
        {Lex::DOT, "DOT"},
        {Lex::CONCAT, "CONCAT"},
        {Lex::ELLIPSIS, "ELLIPSIS"},
        {Lex::LABEL, "LABEL"}
    };
    
    for (const auto& [type, name] : lexTypes) {
        int count = lexemeCount[type];
        if (count > 0){
            double percent = (static_cast<double>(count) / totalLexemes) * 100.0;
            std::cout << "  " << name << ": " << count << " (" << std::fixed << std::setprecision(2) << percent << "%)\n";
        }
    }
    
    std::cout << std::endl;
}

void Scanner::printIdentifiers() {
    if (identifiers.empty()){
        std::cout << "Идентификаторы не найдены.\n";
        return;
    }

    std::vector<IdentifierInfo> sortedIdentifiers = identifiers;
    std::sort(sortedIdentifiers.begin(), sortedIdentifiers.end(), 
        [](const IdentifierInfo& a, const IdentifierInfo& b) {
            std::string aLower = a.name;
            std::string bLower = b.name;
            std::transform(aLower.begin(), aLower.end(), aLower.begin(), ::tolower);
            std::transform(bLower.begin(), bLower.end(), bLower.begin(), ::tolower);
            
            return aLower < bLower;
        });
    
    std::cout << "Список идентификаторов\n";
    for (const auto& info : sortedIdentifiers){
        std::cout << "  " << info.name << " - файл: " << info.filename << ", строка: " << info.line << std::endl;
    }
}