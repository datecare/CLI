#include <iostream>
#include <fstream>
#include "ErrorHandler.h"
#include "Command.h"

bool ErrorHandler::areCorrectOptions(Command* command, std::vector<std::string> opts)
{
	
	if (command->getNumberOfOptions() == 0 && opts.empty()) return true;
	if (command->getNumberOfOptions() == opts.size()) {
		if (command->getName() == "wc" && (opts[0] == "-w" || opts[0] == "-c")) return true;
		if (command->getName() == "head" && opts[0].substr(0, 2) == "-n" && opts[0].size() > 2 && opts[0].size() <= 7) {
			for (char c : opts[0].substr(2)) {
				if (!std::isdigit(c)) {
					std::cerr << "Invalid command options" << std::endl;
					return false;
				}
			}
			return true;
		}
	}
	std::cerr << "Invalid command options" << std::endl;
	return false;
}

bool ErrorHandler::isRecognizedCommand(std::string commandName)
{
	if (Command::knownCommands.find(commandName) == Command::knownCommands.end()) {
		std::cerr << "Unknown command: " << commandName << std::endl;
		return false;
	}
	return true;
}

bool ErrorHandler::isAccessableFile(std::string fileName) {
	std::ifstream file(fileName);
	if (!file.good()) {
		std::cerr << "File can't be found or no permission to access it." << std::endl;
		return false;
	}
	return true;
}

bool ErrorHandler::doesFileExist(std::string fileName) {
	std::ifstream file(fileName);
	if (file.is_open()) std::cerr << "Error! File already exists!" << std::endl;
	return file.is_open();
}

void ErrorHandler::errorCanNotTakeArgs() {
	std::cerr << "Error! This command can't take arguments!" << std::endl;
}

void ErrorHandler::errorInvalidNumOfArgs() {
	std::cerr << "Error! You have entered an invalid number of arguments!" << std::endl;
}

void ErrorHandler::errorFileNameAsString() {
	std::cerr << "Error! Please enter the filename without double quotation marks." << std::endl;
}

void ErrorHandler::errorNoWhitespace() {
	std::cerr << "Error! There must be whitespace before opening quotation marks and after closing quotation marks!" << std::endl;
}

void ErrorHandler::errorMissmatchedMarks() {
	std::cerr << "Error! Opening quotation marks must have their corresponding closing quotation marks!" << std::endl;
}

void ErrorHandler::errorNoFileAfterRedirection()
{
	std::cerr << "Error! Redirection symbols must have a filename after it" << std::endl;
}

void ErrorHandler::errorRedirectionMustBeAtTheEnd()
{
	std::cerr << "Error! Redirection must be at the end of the command!" << std::endl;
}

void ErrorHandler::errorPipeAndRedirection()
{
	std::cerr << "Error! You can't have redirection or arguments in a pipe!" << std::endl;
}

void ErrorHandler::errorFirstInPipeRedirection()
{
	std::cerr << "Error! First command in a pipeline can't have output redirection!" << std::endl;
}

void ErrorHandler::errorLastInPipeRedirection()
{
	std::cerr << "Error! Last command in a pipeline can't have input redirection!" << std::endl;
}

void ErrorHandler::errorArgumentAndInputRedirection()
{
	std::cerr << "Error! You can't have both input redirection and an argument!" << std::endl;
}

void ErrorHandler::errorPromptInvalidArgument()
{
	std::cerr << "Error! Prompt must have one argument, and it must be inside double quote marks" << std::endl;
}

void ErrorHandler::errorTruncateInvalidArgument()
{
	std::cerr << "Error! Truncate must have one argument, and it must be a file name (not inside quotation marks)" << std::endl;
}

void ErrorHandler::errorRmInvalidArgument()
{
	std::cerr << "Error! Rm must have one argument, and it must be a file name (not inside quotation marks)" << std::endl;
}

void ErrorHandler::errorCanNotDeleteFile()
{
	std::cerr << "Error! File can't be deleted." << std::endl;
}

void ErrorHandler::errorTrInvalidNumberOfArguments()
{
	std::cerr << "Error! Tr must have one, two or three arguments" << std::endl;
}

void ErrorHandler::errorTrIfOneArgument() {
	std::cerr << "Error! If Tr has only one argument, it must be inside double quote marks!" << std::endl;
}

void ErrorHandler::errorTrIfTwoArguments() {
	std::cerr << "Error! If Tr has two arguments, second must be inside double quote marks!" << std::endl;
}

void ErrorHandler::errorTrIfThreeArguments()
{
	std::cerr << "Error! If Tr has three arguments, second and third must be inside double quote marks!" << std::endl;
}

void ErrorHandler::errorTrInvalidNumberOfArgumentsWithRedirection() {
	std::cerr << "Error! Tr must have one or two arguments if it there is input redirection" << std::endl;
}

void ErrorHandler::errorTrIfOneArgumentWithRedirection() {
	std::cerr << "Error! If Tr has only one argument (and input redirection), it must be inside double quote marks!" << std::endl;
}

void ErrorHandler::errorTrIfTwoArgumentsWithRedirection() {
	std::cerr << "Error! If Tr has two arguments (with input redirection), both must be inside double quote marks!" << std::endl;
}

void ErrorHandler::errorBatchInvalidNumberOfArguments()
{
	std::cerr << "Error! Batch can't have more than one argument!" << std::endl;
}