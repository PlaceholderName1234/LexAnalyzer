#include "../sourceCodeDriver/Driver.h"
#include <unordered_map>
#include <vector>
#include <memory>

#pragma once

class Scanner 
{
public:
    enum class Lex
    {
        NONE,       
        NAME,
        NUM,
        STRING,
        AND,
        BREAK,
        DO,
        ELSE,
        ELSEIF,
        END,
        FALSE,
        FOR,
        FUNCTION,
        GOTO,
        IF,
        IN,
        LOCAL,
        GLOBAL,
        NIL,
        NOT,
        OR,
        REPEAT,
        RETURN,
        THEN,
        TRUE,
        UNTIL,
        WHILE,
        PLUS,
        MINUS,
        MULT,
        DIV,
        MOD,
        POWER,
        HASH,       // #
        BIT_AND,    // &
        BIT_OR,     // |
        BIT_XOR,    // ~
        BIT_SHL,    // <<
        BIT_SHR,    // >>
        FLOOR_DIV,  // //
        EQ,
        NE,
        LT,
        LE,
        GT,
        GE,
        ASS,
        LPAR,
        RPAR,
        LBRACE,     // {
        RBRACE,     // }
        LBRACK,
        RBRACK,
        SEMI,
        COLON,
        COMMA,
        DOT,
        CONCAT,     // ..
        ELLIPSIS,
        LABEL,      // ::
        EOT
    };
    
    static Lex lex;
    static int numValue;
    static double realValue;
    static std::string stringValue;
    static unsigned int lexPosition;
    static unsigned int lexLine;
    static std::string nameValue;
    static std::string currentFilename;
    
    static int totalLexemes;
    static std::unordered_map<Lex, int> lexemeCount;
    
    struct IdentifierInfo
    {
        std::string name;
        std::string filename;
        unsigned int line;
    };
    static std::vector<IdentifierInfo> identifiers;

    Scanner(Driver &driver, std::shared_ptr<Error> errorPtr);
    
    void nextLex();
    
    static void printStatistics();
    static void printIdentifiers();

private:
    void scanName();
    void scanNum();
    void scanString();
    void scanLongString();
    void skipComment();
    void skipShortComment();
    void skipLongComment();
    int getLongBracketLevel();
    bool isLongBracketStart();
    int getLongBracketLevelAtCurrentPos();
    
    Driver driver;
    std::shared_ptr<Error> errorPtr;

    std::unordered_map<std::string, Lex> lexTable = {
        {"and", Lex::AND},
        {"break", Lex::BREAK},
        {"do", Lex::DO},
        {"else", Lex::ELSE},
        {"elseif", Lex::ELSEIF},
        {"end", Lex::END},
        {"false", Lex::FALSE},
        {"for", Lex::FOR},
        {"function", Lex::FUNCTION},
        {"goto", Lex::GOTO},
        {"if", Lex::IF},
        {"in", Lex::IN},
        {"local", Lex::LOCAL},
        {"global", Lex::GLOBAL},
        {"nil", Lex::NIL},
        {"not", Lex::NOT},
        {"or", Lex::OR},
        {"repeat", Lex::REPEAT},
        {"return", Lex::RETURN},
        {"then", Lex::THEN},
        {"true", Lex::TRUE},
        {"until", Lex::UNTIL},
        {"while", Lex::WHILE},
    };
};