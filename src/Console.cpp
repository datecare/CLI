#include <iostream>
#include "Console.h"
#include "Parser.h"
#include "Reader.h"


Console::Console() : m_promptSymbol("$"), m_running(true) {};

Console* Console::instance() {
    static Console instance;
    return &instance;
}

void Console::run() {
    std::string line;
    StandardInputReader reader = StandardInputReader();
    Parser parser = Parser(reader);

    while (m_running) {
        std::cout << this->getPromptSymbol() << " ";
        parser.loadInput(512);
        parser.parseInput();
    }
}
const std::string& Console::getPromptSymbol() const {
    return m_promptSymbol;
}

void Console::setPromptSymbol(const std::string& newSymbol) {
    m_promptSymbol = newSymbol;
}

void Console::stopApp() {
    m_running = false;
}
