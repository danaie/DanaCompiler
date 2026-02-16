#ifndef __ERRORS__HPP__
#define __ERRORS__HPP__

#include <string>
#include "location.hpp"

// Global line buffer
extern std::string current_line;

// Lexical error
void lexical_error(int line, int column, const std::string &token, const std::string &msg);

// Syntax error
// void syntax_error(const Location &loc, const std::string &msg, const std::string &token = "");
void syntax_error(const Location &loc, const std::string &msg, const std::string &token, const std::string &lexeme);

// Semantic error
void semantic_error(const Location &loc, const std::string &msg);

#endif
