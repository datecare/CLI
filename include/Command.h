#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <unordered_set>
#include <functional>
#include <vector>

class Parser;
class Token;

class Command {
public:
	virtual std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) = 0;
	const std::string& getName() const;
	const int getNumberOfOptions() const;
	const bool hasArgument() const;
	static Command* buildCommand(std::string type);
	
	static std::unordered_set<std::string> knownCommands;
	static std::unordered_set<std::string> noArgCommands;

protected:
	Command(std::string name, int options, bool arg);
	std::string name;
	int numberOfOptions;
	bool hasArg;
};

//	 DERIVED CLASSES

class Echo : public Command {
public:
	Echo();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Time : public Command {
public:
	 Time();
	 std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Date : public Command {
public:
	Date();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Touch : public Command {
public:
	Touch();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Wc : public Command {
public:
	Wc();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Exit : public Command {
public:
	Exit();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Prompt : public Command {
public:
	Prompt();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Truncate : public Command {
public:
	Truncate();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Rm : public Command {
public:
	Rm();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Tr : public Command {
public:
	Tr();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Head : public Command {
public:
	Head();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};

class Batch : public Command {
public:
	Batch();
	std::string run(const std::vector<Token>& tokens, const std::vector<std::string>& opts, const std::string inputStream, Parser& parser) override;
};



//  Command methods

inline Command::Command(std::string name, int options, bool hasArgument): name(name), numberOfOptions(options), hasArg(hasArgument) {}

inline const std::string& Command::getName() const {
	return name;
}

inline const int Command::getNumberOfOptions() const {
	return numberOfOptions;
}

inline const bool Command::hasArgument() const {
	return hasArg;
}
#endif