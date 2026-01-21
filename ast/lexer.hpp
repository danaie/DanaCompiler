#ifndef __LEXER__HPP__
#define __LEXER__HPP__

#include "location.hpp"

int yylex();
void yyerror(const char *msg);
void yyerror(const Location& loc, const char* msg);

#endif