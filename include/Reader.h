#ifndef READER_H
#define READER_H

#include <string>
#include <fstream>

class Reader {
public:
	virtual std::string readLine() = 0;

protected:
	Reader();
	virtual ~Reader();
};

class StandardInputReader : public Reader {
public:
	StandardInputReader();
	std::string readLine() override;
	std::string readLine(int maxChar);
	std::string readUntilEOF();
};

class FileReader : public Reader {
public:
	FileReader(const std::string& fileName);
	void openFile();
	void closeFile();
	std::string readLine() override;
	std::string readAll();
	void writeToFile(const std::string& content);
	void appendToFile(const std::string& content);
	~FileReader();

private:
	std::string m_fileName;
	std::ifstream m_inputStream;
};

inline Reader::Reader() {};
inline Reader::~Reader() {};

#endif

