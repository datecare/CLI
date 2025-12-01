#include <sstream>
#include <iostream>
#include "Parser.h"
#include "Reader.h"
#include "ErrorHandler.h"
#include "Token.h"
#include "Command.h"

Parser::Parser(StandardInputReader& reader) : m_reader(reader) {}

void Parser::loadInput(int maxChar) {
    m_input = m_reader.readLine(maxChar);
}

std::string Parser::extractArgument(Token t)
{
    std::string content = t.getContent();
    if (t.getType() == "string")
    {
        return content;
    }
    else
    {
        if (!ErrorHandler::isAccessableFile(content)) return "";
        FileReader fr(content);
        return fr.readAll();
    }
}

std::string Parser::extractMultiLine()
{
    return this->m_reader.readUntilEOF();
}



bool Parser::stringEmptyOrWhitespace(const std::string& str) {
    for (char c : str) {
        if (!isspace(c)) return false;
    }
    return true;
}

void Parser::parseCommand(std::string commandLine, std::string& inputStream, std::string& outputFile, std::vector<std::string>* commands, int& inPipe, bool& append, bool& error) {
    std::istringstream iss(commandLine);


    // COMMAND NAME
    std::string commandName;
    iss >> commandName;
    if (!ErrorHandler::isRecognizedCommand(commandName)) { error = true;  return; }

    Command* command = Command::buildCommand(commandName);

    // COMMAND OPTIONS
    std::vector<std::string> opts;
    std::string opt;
    for (int i = 0; i < command->getNumberOfOptions(); i++) {
        iss >> opt;
        opts.push_back(opt);
    }
    if (!ErrorHandler::areCorrectOptions(command, opts)) { error = true;  return; }

    // PARSE THE COMMAND TOKENS
    std::vector<Token> tokens;
    std::string rest;
    std::string temporary;
    getline(iss, rest);
    bool inString = false;
    bool nextMustWhitespace = false;
    char chBefore = ' ';
    for (char c : rest) {
        // Required space after and before tokens
        if (nextMustWhitespace) {
            if (!isspace(static_cast<unsigned char>(c))) {
                ErrorHandler::errorNoWhitespace(); { error = true;  return; }
            }
            nextMustWhitespace = false;
        }
        // Handling string input
        if (c == '"') {
            if (inString) {
                inString = false;
                tokens.push_back(Token("string", temporary));
                temporary = "";
                nextMustWhitespace = true;
            }
            else
            {
                if (!isspace(static_cast<unsigned char>(chBefore))) {
                    ErrorHandler::errorNoWhitespace(); { error = true;  return; }
                }
                inString = true;
            }
        }
        // Whitespace logic
        else if (isspace(static_cast<unsigned char>(c)))
        {
            if (inString) {
                temporary += c;
            }
            else
            {
                if (!isspace(static_cast<unsigned char>(chBefore)) && chBefore != '"') {
                    if (temporary[0] == '<') {
                        if (temporary.length() != 1) {
                            tokens.push_back(Token("inputRedirection", temporary.substr(1)));
                        }
                        else
                        {
                            tokens.push_back(Token("nextInputRedirection", "<"));
                        }
                    }
                    else if (temporary.length() >= 2 && temporary[0] == '>' && temporary[1] == '>') {
                        if (temporary.length() != 2) {
                            tokens.push_back(Token("outputAppendRedirection", temporary.substr(2)));
                        }
                        else
                        {
                            tokens.push_back(Token("nextOutputAppendRedirection", ">>"));
                        }
                    }
                    else if (temporary[0] == '>') {
                        if (temporary.length() != 1) {
                            tokens.push_back(Token("outputRedirection", temporary.substr(1)));
                        }
                        else
                        {
                            tokens.push_back(Token("nextOutputRedirection", ">"));
                        }
                    }
                    else {
                        tokens.push_back(Token("file", temporary));
                    }
                    temporary = "";
                }
            }
        }

        // If the character is not whitespace or double quotation mark just add it to the temporary string
        else {
            temporary += c;
        }
        chBefore = c;
    }
    if (inString) {
        ErrorHandler::errorMissmatchedMarks(); { error = true;  return; }
    }
    if (temporary != "") {
        if (temporary[0] == '<') {
            if (temporary.length() != 1) {
                tokens.push_back(Token("inputRedirection", temporary.substr(1)));
            }
            else
            {
                tokens.push_back(Token("nextInputRedirection", "<"));
            }
        }
        else if (temporary.length() >= 2 && temporary[0] == '>' && temporary[1] == '>') {
            if (temporary.length() != 2) {
                tokens.push_back(Token("outputAppendRedirection", temporary.substr(2)));
            }
            else
            {
                tokens.push_back(Token("nextOutputAppendRedirection", ">>"));
            }
        }
        else if (temporary[0] == '>') {
            if (temporary.length() != 1) {
                tokens.push_back(Token("outputRedirection", temporary.substr(1)));
            }
            else
            {
                tokens.push_back(Token("nextOutputRedirection", ">"));
            }
        }
        else {
            tokens.push_back(Token("file", temporary));
        }
    }



    //std::cout << "Tokens: " << std::to_string(tokens.size()) << std::endl;

/*     for (int i = 0; i < tokens.size(); i++) {
         Token t = tokens[i];
         std::cout << "(" << t.getType() << ", " << t.getContent() << ")" << std::endl;
     }*/


    for (int i = 0; i < tokens.size(); i++) {
        Token& t = tokens[i];
        i++;
        if (t.getType() == "nextInputRedirection") {
            if (i >= tokens.size() || tokens[i].getType() != "file") {
                ErrorHandler::errorNoFileAfterRedirection(); { error = true;  return; }
            }
            std::cout << "This has indeed occurred\n";
            t.setType("inputRedirection");
            t.setContent(tokens[i].getContent());
            tokens.erase(tokens.begin() + i);
            i--;
        }
        else if (t.getType() == "nextOutputAppendRedirection") {
            if (i >= tokens.size() || tokens[i].getType() != "file") {
                ErrorHandler::errorNoFileAfterRedirection(); { error = true;  return; }
            }
            t.setType("outputAppendRedirection");
            t.setContent(tokens[i].getContent());
            tokens.erase(tokens.begin() + i);
        }
        else if (t.getType() == "nextOutputRedirection") {
            if (i >= tokens.size() || tokens[i].getType() != "file") {
                ErrorHandler::errorNoFileAfterRedirection(); { error = true;  return; }
            }
            t.setType("outputRedirection");
            t.setContent(tokens[i].getContent());
            tokens.erase(tokens.begin() + i);
        }
        i--;
    }

    //std::cout << "\nNew: \n";
    //for (int i = 0; i < tokens.size(); i++) {
    //    Token t = tokens[i];
    //    std::cout << "(" << t.getType() << ", " << t.getContent() << ")" << std::endl;
    //}

    for (int i = 0; i < tokens.size(); i++) {
        Token& t = tokens[i];
        if (t.isRedirection())
        {
            if ((commands != nullptr && (*commands).size() != 1)) {
                if (inPipe == 1) {
                    ErrorHandler::errorPipeAndRedirection(); { error = true;  return; }
                }
                else if (inPipe == 0 && !(t.getType() == "inputRedirection")) {
                    ErrorHandler::errorFirstInPipeRedirection(); { error = true;  return; }
                }
                else if (inPipe == 2 && t.getType() == "inputRedirection") {
                    ErrorHandler::errorLastInPipeRedirection(); { error = true;  return; }
                }
            }

            if (i != tokens.size() - 2 && i != tokens.size() - 1) {
                ErrorHandler::errorRedirectionMustBeAtTheEnd(); { error = true;  return; }
            }
            else if (i == tokens.size() - 2 && !tokens[i + 1].isRedirection()) {
                ErrorHandler::errorRedirectionMustBeAtTheEnd(); { error = true;  return; }
            }
            if (t.getType() == "inputRedirection") {
                if (!ErrorHandler::isAccessableFile(t.getContent())) { error = true;  return; }
                inputStream = extractArgument(t);
                tokens.erase(tokens.begin() + i);
                i--;
            }
            else {
                outputFile = t.getContent();
                if (t.getType() == "outputRedirection") append = false;
                else if (t.getType() == "outputAppendRedirection") append = true;
                tokens.erase(tokens.begin() + i);
                i--;
            }
        }
    }



    //std::cout << "\nLast: \n";

    //for (int i = 0; i < tokens.size(); i++) {
    //    Token t = tokens[i];
    //    std::cout << "(" << t.getType() << ", " << t.getContent() << ")" << std::endl;
    //}

    inputStream = command->run(tokens, opts, inputStream, *this);

    if (commands != nullptr) {
        if (commandLine == (*commands)[0]) inPipe = 1;
        if ((*commands).size() >= 2) {
            if (commandLine == (*commands)[(*commands).size() - 2]) inPipe = 2;
        }

    }

    // The only place dynamic memory is used is the object command due to polymorphism, so manual cleanup is needed
    delete command;
}

void Parser::parseInput() {
    if (stringEmptyOrWhitespace(m_input)) return;

    std::vector<std::string> commands;
    std::stringstream ss(m_input);
    std::string command;

    while (std::getline(ss, command, '|')) {
        command.erase(0, command.find_first_not_of(" \t"));
        command.erase(command.find_last_not_of(" \t") + 1);
        if (!command.empty()) {
            commands.push_back(command);
        }
    }

    std::string inputStream;
    std::string outputFile;

    int inPipe = 0;
    /*
        0 - first command
        1 - in pipe
        2 - last command
    */

    bool append = false;
    bool error = false;


    for (std::string commandLine : commands) {
        parseCommand(commandLine, inputStream, outputFile, &commands, inPipe, append, error);
        if (error)  return;

    }

    if (outputFile == "") {
        std::cout << inputStream;
    }
    else {
        FileReader f(outputFile);
        if (append) f.appendToFile(inputStream);
        else f.writeToFile(inputStream);
    }

    std::cout << std::endl;

}