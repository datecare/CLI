#include <ctime>
#include <iostream>
#include <sstream>
#include <fstream>
#include <filesystem>
#include "Console.h"
#include "Command.h"
#include "ErrorHandler.h"
#include "Parser.h"
#include "Token.h"
#include "Reader.h"


std::unordered_set<std::string> Command::knownCommands = {"echo", "time", "date", "touch", "wc", "exit", "prompt", "truncate", "rm", "tr", "head", "batch"};


// Konstruktori pojedinačnih komandi
Echo::Echo(): Command("echo", 0, true) {}
Time::Time(): Command("time", 0, false) {}
Date::Date() : Command("date", 0, false) {}
Touch::Touch() : Command("touch", 0, true) {}
Wc::Wc() : Command("wc", 1, true) {}
Exit::Exit() : Command("exit", 0, false) {}
Prompt::Prompt() : Command("prompt", 0, false) {}
Truncate::Truncate() : Command("truncate", 0, false) {}
Rm::Rm() : Command("rm", 0, false) {}
Tr::Tr() : Command("tr", 0, true) {}
Head::Head() : Command("head", 1, true) {}
Batch::Batch() : Command("batch", 0, true) {}



// Metoda koja vraća objekat izvedene klase na osnovu imena komande
Command* Command::buildCommand(std::string type) {
	if (type == "echo") return new Echo();
	else if (type == "time") return new Time();
	else if (type == "date") return new Date();
	else if (type == "touch") return new Touch();
	else if (type == "wc") return new Wc();
	else if (type == "prompt") return new Prompt();
	else if (type == "truncate") return new Truncate();
	else if (type == "rm") return new Rm();
	else if (type == "tr") return new Tr();
	else if (type == "head") return new Head();
	else if (type == "batch") return new Batch();
	else return new Exit();
}

/*
			IMPLEMENTACIJE SAMIH KOMANDI ISPOD
*/

std::string Echo::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) {
	std::string input;
	if (!tokens.empty()) {
		if (tokens.size() != 1) {
			ErrorHandler::errorInvalidNumOfArgs(); return "";
		}
		if (inputStream != "") {
			ErrorHandler::errorArgumentAndInputRedirection(); return "";
		}
		input = parser.extractArgument(tokens[0]);
	}
	else
	{
		if (inputStream != "") return inputStream;
		input = parser.extractMultiLine();
		// Potentially remove below?
		if (input.length() != 0 && input[input.length() - 1] == '\n') input = input.substr(0, input.length() - 1);
	}
	return input;
}

std::string Time::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) {
	if (!tokens.empty()) {
		ErrorHandler::errorCanNotTakeArgs();
		return "";
	}
	std::time_t time = std::time(nullptr);
	struct tm localTime;
	#ifdef _WIN32
		localtime_s(&localTime, &time);
	#else
		localtime_r(&time, &localTime); 
	#endif

	char timeSeperator = ':';

	std::string output;

	output += std::to_string(localTime.tm_hour) + timeSeperator;
	if (localTime.tm_min < 10) output += '0';
	output += std::to_string(localTime.tm_min) + timeSeperator;
	if (localTime.tm_sec < 10) output += '0';
	output += std::to_string(localTime.tm_sec);
	return output;
}

std::string Date::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) {
	if (!tokens.empty()) {
		ErrorHandler::errorCanNotTakeArgs();
		return "";
	}
	std::time_t time = std::time(nullptr);
	struct tm localTime;
	#ifdef _WIN32
		localtime_s(&localTime, &time);  
	#else
		localtime_r(&time, &localTime);
	#endif

	char dateSeperator = '.';

	std::string output;

	if (localTime.tm_mday < 10) output += '0';
	output += std::to_string(localTime.tm_mday) + dateSeperator;
	if (localTime.tm_mon + 1 < 10) output += '0';
	output += std::to_string(localTime.tm_mon + 1) + dateSeperator + std::to_string(localTime.tm_year + 1900) + dateSeperator;
	return output;
}

std::string Touch::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) {
	if (tokens.size() != 1) {
		ErrorHandler::errorInvalidNumOfArgs(); return "";
	}
	if (tokens.front().getType() == "string") {
		ErrorHandler::errorFileNameAsString();  return "";
	}
	std::string fileName = tokens.front().getContent();
	if (ErrorHandler::doesFileExist(fileName)) return "";
	std::ofstream file(fileName);
	if (!file) {
		std::cerr << "Error: Could not create file." << std::endl;
	}
	return "";
}

std::string Wc::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) {
	std::string input;
	if (!tokens.empty()) {
		if (inputStream != "") {
			ErrorHandler::errorArgumentAndInputRedirection(); return "";
		}
		if (tokens.size() != 1) {
			ErrorHandler::errorInvalidNumOfArgs(); return "";
		}
		input = parser.extractArgument(tokens[0]);
	}
	else
	{
		if (inputStream != "") input = inputStream;
		else {
			input = parser.extractMultiLine();
		}
	}

	std::string output;

	if (opts[0] == "-w") {
		bool inWord = false;
		int wordCount = 0;
		for (char c : input) {
			if (std::isspace(static_cast<unsigned char>(c))) {

				inWord = false;
			}
			else if (!inWord) {
				inWord = true;
				wordCount++;
			}
		}
		output += std::to_string(wordCount);
	}
	else {
		int charCount = 0;
		for (char c : input) charCount++;
		output += std::to_string(charCount);
	}
	return output;
}

std::string Exit::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) {
	Console::instance()->stopApp();
	return "";
}

std::string Prompt::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser)
{
	if (tokens.size() != 1 || tokens[0].getType() != "string") {
		ErrorHandler::errorPromptInvalidArgument(); return "";
	}
	Console::instance()->setPromptSymbol(tokens[0].getContent());
	return "";
}

std::string Truncate::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser)
{
	if (tokens.size() != 1 || tokens[0].getType() != "file") {
		ErrorHandler::errorTruncateInvalidArgument(); return "";
	}
	std::ofstream ofs(tokens[0].getContent(), std::ios::out | std::ios::trunc);
	return "";
}

std::string Rm::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser)
{
	if (tokens.size() != 1 || tokens[0].getType() != "file") {
		ErrorHandler::errorRmInvalidArgument(); return "";
	}
	if (!std::filesystem::remove(tokens[0].getContent())) {
		ErrorHandler::errorCanNotDeleteFile();
	}

	return "";
}

std::string Tr::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser)
{
	std::string input;
	std::string what;
	std::string with;
	if (inputStream == "") {
		if (tokens.size() != 1 && tokens.size() != 2 && tokens.size() != 3) {
			ErrorHandler::errorTrInvalidNumberOfArguments(); return "";
		}
		else if (tokens.size() == 1) {
			if (tokens[0].getType() != "string") {
				ErrorHandler::errorTrIfOneArgument(); return "";
			}
			what = tokens[0].getContent();
			input = parser.extractMultiLine();
			if (input.length() != 0 && input[input.length() - 1] == '\n') input = input.substr(0, input.length() - 1);
		}
		else if (tokens.size() == 2) {
			if (tokens[0].getType() == "string" && tokens[1].getType() == "string") {
				what = tokens[0].getContent();
				with = tokens[1].getContent();
				input = parser.extractMultiLine();
				if (input.length() != 0 && input[input.length() - 1] == '\n') input = input.substr(0, input.length() - 1);
			}
			else if (tokens[0].getType() == "file" && tokens[1].getType() == "string") {
				what = tokens[1].getContent();
				input = parser.extractArgument(tokens[0]);
			}
			else {
				ErrorHandler::errorTrIfTwoArguments(); return "";
			}
		}
		else if (tokens.size() == 3) {
			if (tokens[0].getType() == "string" && tokens[1].getType() == "string" && tokens[2].getType() == "string") {
				what = tokens[1].getContent();
				with = tokens[2].getContent();
				input = tokens[0].getContent();
			}
			else if (tokens[0].getType() == "file" && tokens[1].getType() == "string" && tokens[2].getType() == "string") {
				what = tokens[1].getContent();
				with = tokens[2].getContent();
				input = parser.extractArgument(tokens[0]);
			}
			else {
				ErrorHandler::errorTrIfThreeArguments(); return "";
			}
		}
	}
	else {
		if (tokens.size() != 1 && tokens.size() != 2) {
			ErrorHandler::errorTrInvalidNumberOfArgumentsWithRedirection(); return "";
		}
		else if (tokens.size() == 1) {
			if (tokens[0].getType() != "string") {
				ErrorHandler::errorTrIfOneArgumentWithRedirection(); return "";
			}
			what = tokens[0].getContent();
			input = inputStream;
		}
		else if (tokens.size() == 2) {
			if (tokens[0].getType() != "string" || tokens[0].getType() != "string") {
				ErrorHandler::errorTrIfTwoArgumentsWithRedirection(); return "";
			}
			what = tokens[0].getContent();
			with = tokens[1].getContent();
			input = inputStream;
		}
	}
	
	size_t pos = 0;
	while ((pos = input.find(what, pos)) != std::string::npos) {
		input.replace(pos, what.length(), with);
		pos += with.length(); 
	}

	return input;
}

std::string Head::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser)
{
	int opt;
	try { opt = std::stoi(opts[0].substr(2)); } catch (...) {
		return "";
	}

	std::string input;
	if (!tokens.empty()) {
		if (tokens.size() != 1) {
			ErrorHandler::errorInvalidNumOfArgs(); return "";
		}
		if (inputStream != "") {
			ErrorHandler::errorArgumentAndInputRedirection(); return "";
		}
		input = parser.extractArgument(tokens[0]);
	}
	else
	{
		if (inputStream != "") input = inputStream;
		else {
			input = parser.extractMultiLine();
			if (input.length() != 0 && input[input.length() - 1] == '\n') input = input.substr(0, input.length() - 1);
		}
	}

	std::stringstream ss(input);
	std::string line;
	std::string result_string = "";
	int lines_extracted = 0;

	while (lines_extracted < opt && std::getline(ss, line)) {
		result_string += line;
		lines_extracted++;
		if (lines_extracted < opt && !ss.eof()) {
			result_string += "\n";
		}
	}

	return result_string;
}

std::string Batch::run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser)
{
	std::string input;
	if (tokens.size() > 1) {
		ErrorHandler::errorBatchInvalidNumberOfArguments(); return "";
	}
	else if (tokens.size() == 1) {
		if (inputStream != "") {
			ErrorHandler::errorArgumentAndInputRedirection(); return "";
		}
		input = parser.extractArgument(tokens[0]);
	}
	else {
		if (inputStream != "") {
			input = inputStream;
		}
		else {
			input = parser.extractMultiLine();
		}
	}

	std::vector<std::string> lines;
	std::istringstream iss(input);
	std::string line;

	while (std::getline(iss, line)) {
		lines.push_back(line);
	}

	for (std::string line : lines) {
		std::string inputStream;
		std::string outputFile;
		int inPipe;
		bool append;
		bool error;
		parser.parseCommand(line, inputStream, outputFile, nullptr, inPipe, append, error);

		if (outputFile == "") {
			std::cout << inputStream << std::endl;
		}
		else {
			FileReader f(outputFile);
			if (append) f.appendToFile(inputStream);
			else f.writeToFile(inputStream);
		}
		
	}



	return "";
}


