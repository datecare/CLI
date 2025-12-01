#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <limits>
#include "Reader.h"

StandardInputReader::StandardInputReader() {};

std::string StandardInputReader::readLine() {
	std::string line;
	std::getline(std::cin, line);
	std::cin.clear();
	return std::move(line);
};

std::string StandardInputReader::readLine(int maxChar) {
	std::string line;
	char ch;
	int charCount = 0;

	
	while (std::cin.get(ch) && charCount < maxChar) {
		if (ch == '\n') {
			break;
		}
		line += ch;
		charCount++;
	}
	if (charCount >= maxChar) {
		if (ch != '\n') std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	std::cin.clear();
	return std::move(line);
}

std::string StandardInputReader::readUntilEOF() {
	std::string line;
	char c;
	while (std::cin.get(c)) {
		line += c;
	}
	std::cin.clear();
	return std::move(line);
}

FileReader::FileReader(const std::string& fileName) : m_fileName(fileName) {
	this->m_inputStream = std::ifstream(fileName);
}

FileReader::~FileReader() {
	this->m_inputStream.close();
}

void FileReader::openFile() {
	this->m_inputStream.close();
	this->m_inputStream = std::ifstream(m_fileName);
}

void FileReader::closeFile() {
	this->m_inputStream.close();
}

std::string FileReader::readLine() {
	std::string str;
	if (!this->m_inputStream.is_open()) {
		openFile();
	}
	if (this->m_inputStream.is_open()) std::getline(this->m_inputStream, str);
	return std::move(str);
}


std::string FileReader::readAll() {
	if (!this->m_inputStream.is_open()) {
		openFile();
	}
	std::ostringstream buffer;
	buffer << this->m_inputStream.rdbuf();

	std::string all = buffer.str();
	return std::move(all);
}

void FileReader::writeToFile(const std::string& content)
{
	std::ofstream outFile(m_fileName);

	if (!outFile.is_open()) {
		std::cerr << "Error: Could not open file for writing " << m_fileName << std::endl;
		return;
	}

	outFile << content;

	if (outFile.fail()) {
		std::cerr << "Error: Failed to write content to file: " << m_fileName << std::endl;
		outFile.close();
		return;
	}

	outFile.close();
}

void FileReader::appendToFile(const std::string& content) {

	std::ofstream outFile(m_fileName, std::ios::app);

	if (!outFile.is_open()) {
		std::cerr << "Error: Could not open file for appending: " << m_fileName << std::endl;
		return;
	}

	outFile << content;
	if (outFile.fail()) {
		std::cerr << "Error: Failed to append content to file: " << m_fileName << std::endl;
		outFile.close();
		return;
	}

	outFile.close();
}

