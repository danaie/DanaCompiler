#ifndef __LEXER__HPP__
#define __LEXER__HPP__

#include <iostream>
#include <sstream>
#include "location.hpp"

int yylex();
void yyerror(const Location& loc, const std::string& msg);
void yyerror(const char* msg);
void yyerror(const Location& loc, const char* msg);

#endif