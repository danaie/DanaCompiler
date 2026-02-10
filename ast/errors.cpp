#include "errors.hpp"
#include <iostream>
#include <cstdlib>

std::string current_line; // define the global line buffer

// Helper to print caret
static void print_caret(int col, int length = 1) {
    if (!current_line.empty()) {
        std::cerr << current_line << std::endl;
        if (col > 1) std::cerr << std::string(col - 1, ' ');
        std::cerr << std::string(length, '^') << std::endl;
    }
}

// ------------------- Lexical Errors -------------------
void lexical_error(int line, int column, const std::string &token, const std::string &msg) {
    std::cerr << "\033[1;31mLexical Error\033[0m at "
              << line << ":" << column << ": " << msg << std::endl;
    std::cerr << "Offending token: '" << token << "'" << std::endl;
    // print_caret(column, token.length());
    exit(1);
}

// ------------------- Syntax Errors -------------------
// void syntax_error(const Location &loc, const std::string &msg, const std::string &token) {
//     std::cerr << "\033[1;31mSyntax Error\033[0m at "
//               << loc.first_line << ":" << loc.first_column
//               << "-" << loc.last_line << ":" << loc.last_column
//               << ": " << msg << std::endl;
//     if (!token.empty()) {
//         std::cerr << "Unexpected token: '" << token << "'" << std::endl;
//         // print_caret(loc.first_column, token.length());
//     }
//     exit(1);
// }

void syntax_error(const Location &loc, const std::string &msg, const std::string &token, const std::string &lexeme)
{
    std::cerr << "\033[1;31mSyntax Error\033[0m at "
              << loc.first_line << ":" << loc.first_column
              << "-" << loc.last_line << ":" << loc.last_column
              << ": " << msg << "\n";

    if (!token.empty())
        std::cerr << "Unexpected token: " << token;

    // if (!lexeme.empty())
    //     std::cerr << " (" << lexeme << ")";

    std::cerr << std::endl;

    exit(1);
}


// ------------------- Semantic Errors -------------------
void semantic_error(const Location &loc, const std::string &msg) {
    std::cerr << "\033[1;31mSemantic Error\033[0m at "
              << loc.first_line << ":" << loc.first_column
              << "-" << loc.last_line << ":" << loc.last_column
              << ": " << msg << std::endl;
    // print_caret(loc.first_column); 
    exit(1);
}
