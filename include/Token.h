#ifndef TOKEN_H
#define TOKEN_H

#include <string>

class Token {
public:
	Token(std::string type, std::string content);
	const std::string& getContent() const;
	const std::string& getType() const;
	void setContent(std::string content);
	void setType(std::string type);
	bool isRedirection();
protected:
	std::string m_type;
	std::string m_content;
};

inline const std::string& Token::getContent() const {
	return m_content;
}

inline const std::string& Token::getType() const {
	return m_type;
}

inline void Token::setContent(std::string content) {
	m_content = content;
}

inline void Token::setType(std::string type) {
	m_type = type;
}

inline Token::Token(std::string type, std::string content) : m_content(content), m_type(type) {}

inline bool Token::isRedirection() {
	return m_type == "inputRedirection" || m_type == "outputRedirection" || m_type == "outputAppendRedirection";
}
#endif