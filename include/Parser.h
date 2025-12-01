#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
class StandardInputReader;
class Token;

class Parser {
public:
	Parser(StandardInputReader& reader);
	void parseInput();
	void loadInput(int maxChar);
	static bool stringEmptyOrWhitespace(const std::string& str);
	void parseCommand(std::string commandLine, std::string& inputStream, std::string& outputFile, std::vector<std::string>* commands, int& inPipe, bool& append, bool& error);
	std::string extractArgument(Token t);
	std::string extractMultiLine();

private:
	std::string m_input;
	StandardInputReader& m_reader;
};

#endif