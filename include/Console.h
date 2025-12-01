#ifndef CONSOLE_H
#define CONSOLE_H

#include <string>

class Console {
public:
	static Console* instance();
	void run();
	void stopApp();
	const std::string& getPromptSymbol() const;
	void setPromptSymbol(const std::string& newPrompt);	
private:
	Console();
	std::string m_promptSymbol;
	bool m_running;
};

#endif