#include "errors.hpp"
#include <iostream>
#include <cstdlib>

std::string current_line;

// ------------------- Lexical Errors -------------------
void lexical_error(int line, int column, const std::string &token, const std::string &msg) {
    std::cerr << "\033[1;31mLexical Error\033[0m at "
              << line << ":" << column << ": " << msg << std::endl;
    std::cerr << "Offending token: '" << token << "'" << std::endl;
    exit(1);
}

// ------------------- Syntax Errors -------------------
void syntax_error(const Location &loc, const std::string &msg, const std::string &token, const std::string &lexeme)
{
    std::cerr << "\033[1;31mSyntax Error\033[0m at "
              << loc.first_line << ":" << loc.first_column
              << "-" << loc.last_line << ":" << loc.last_column
              << ": " << msg << token << "\n";

    std::cerr << std::endl;

    exit(1);
}

// ------------------- Semantic Errors -------------------
void semantic_error(const Location &loc, const std::string &msg) {
    std::cerr << "\033[1;31mSemantic Error\033[0m at "
              << loc.first_line << ":" << loc.first_column
              << "-" << loc.last_line << ":" << loc.last_column
              << ": " << msg << std::endl;
    exit(1);
}
