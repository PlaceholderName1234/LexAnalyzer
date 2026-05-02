#include "iostream"
#include "sourceCodeDriver/Driver.h"
#include "parser/Parser.h"
#include "error/Error.h"
#include "scanner/Scanner.h"

std::string getFileName(const std::string& path)
{
    size_t lastSlash = path.find_last_of("/\\");
    
    if (lastSlash != std::string::npos)
    {
        return path.substr(lastSlash + 1);
    }
    
    return path;
}

int main(int argc, char const *argv[])
{   
    std::cout << "Лексический анализатор языка Lua" << std::endl;
    
    if (argc < 2) 
    {
        std::cerr << "Ошибка: не указаны файлы для анализа" << std::endl;
    }
    
    std::shared_ptr<Error> errorPtr = std::make_shared<Error>();
    
    for (int i = 1; i < argc; i++)
    {
        std::string fullPath = argv[i];
        std::string fileName = getFileName(fullPath);

        Scanner::currentFilename = fileName;

        std::cout << "\n\nОбработка файла: " << fileName << "\n\n";
        
        Driver driver(errorPtr);
        
        driver.resetText(argv[i]);

        Scanner scanner(driver, errorPtr);
        Parser parser(scanner, errorPtr);
        
        parser.compile();
    }
    
    Scanner::printStatistics();
    Scanner::printIdentifiers();
    
    return 0;
}

// chcp 65001
// ./Compiler ../CodeExamples/Example1.lua ../CodeExamples/Example2.lua

// нужно ли переполнение
// лексикографический порядок???