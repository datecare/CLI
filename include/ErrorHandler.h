#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H

#include <vector>
#include <string>

class Command;

class ErrorHandler {
public:
	static bool areCorrectOptions(Command* command, std::vector<std::string> opts);
	static bool isRecognizedCommand(std::string name);
	static bool isAccessableFile(std::string fileName);
	static bool doesFileExist(std::string fileName);
	static void errorCanNotTakeArgs();
	static void errorInvalidNumOfArgs();
	static void errorFileNameAsString();
	static void errorNoWhitespace();
	static void errorMissmatchedMarks();
	static void errorNoFileAfterRedirection();
	static void errorRedirectionMustBeAtTheEnd();
	static void errorPipeAndRedirection();
	static void errorFirstInPipeRedirection();
	static void errorLastInPipeRedirection();
	static void errorArgumentAndInputRedirection();
	static void errorPromptInvalidArgument();
	static void errorTruncateInvalidArgument();
	static void errorRmInvalidArgument();
	static void errorCanNotDeleteFile();
	static void errorTrInvalidNumberOfArguments();
	static void errorTrIfOneArgument();
	static void errorTrIfTwoArguments();
	static void errorTrIfThreeArguments();
	static void errorTrInvalidNumberOfArgumentsWithRedirection();
	static void errorTrIfOneArgumentWithRedirection();
	static void errorTrIfTwoArgumentsWithRedirection();
	static void errorBatchInvalidNumberOfArguments();



};

#endif