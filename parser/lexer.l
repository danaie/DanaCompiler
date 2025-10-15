%{
#include "lexer.hpp"
#include "parser.hpp"
#include <stack>

#define T_eof   0

int lineno = 1;
int comment_depth = 0;
char error_msg[256];

int indent_depth = 0;
int white_counter = 0;
bool is_empty_line = true;

std::stack<int> drivers; // keeps white_counter of drivers


%}

D [0-9]
HEX [a-f0-9]
L [A-Za-z]
W [ \t\r]
ESC [ \r\0\\\'\"]
OP [\+\-\*/\%\!\&\|=<>\(\)\[\]\,\:\;\.]

%option noyywrap
%x COMMENT

%%
"and"           { return T_and; }
"as"            { return T_as; }
"begin"         { return T_begin; }
"break"         { return T_break; }
"byte"          { return T_byte; }
"continue"      { return T_continue; }
"decl"          { return T_decl; }
"def"           { drivers.push(white_counter); return T_def; }
"elif"          { drivers.push(white_counter); return T_elif; }
"else"          { drivers.push(white_counter); return T_else; }
"end"           { return T_end; }
"exit"          { return T_exit; }
"false"         { return T_false; }
"if"            { drivers.push(white_counter); return T_if; }
"is"            { return T_is; }
"int"           { return T_int; }
"loop"          { drivers.push(white_counter); return T_loop; }
"not"           { return T_not; }
"or"            { return T_or; }
"ref"           { return T_ref; }
"return"        { return T_return; }
"skip"          { return T_skip; }
"true"          { return T_true; }
"var"           { return T_var; }


"<>"            { return T_neq; }
"<="            { return T_lesEq; }
">="            { return T_grEq; }
":="            { return T_assign; }

{OP}  { return yytext[0]; }

{D}+            { return T_const_int; }

{L}({L}|{D}|\_)*  { return T_id; }

#.*             { /* nothing */ }       

<INITIAL>{
"(*"              { comment_depth = 1; BEGIN(COMMENT); }
}
<COMMENT>{
  "(*"        { comment_depth++; }
  "*)"        { 
                 comment_depth--;
                 if (comment_depth == 0) {
                     BEGIN(INITIAL);
                 }
              }
  \n          { lineno++; }
  <<EOF>>     {
                sprintf(error_msg, "Error: Unfinished comment\n");
                yyerror(error_msg);
              }
  .           { /* nothing */ }
}

^[ \t]*\n {printf("found empty line at %d", lineno); lineno++;}

\n{W}*        { lineno++; white_counter = 0;
                    
                    for (int i=1; i<yyleng; i++) 
                      if (yytext[i] == ' ') white_counter++;
                      else if (yytext[i] == '\t') white_counter+=4;
                    
                    printf("white_counter = %d at line %d\n", white_counter, lineno);

                    if (!drivers.empty() && white_counter <= drivers.top()) {
                      printf("top before pop %d while white_counter %d at line %d\n", drivers.top(), white_counter, lineno);
                      drivers.pop();
                      printf("top before pop %d at line %d\n", drivers.top(), lineno);
                      return T_autoend;}
                    
                  }

{W}+             { /* nothing */ }




'([^\'\\]|(\\"x"{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t|\\)'|''         { return T_const_char; }
\"([^\"\\]|(\\"x"{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t|\\)*\"|\"\"    { return T_string_literal; }

\"[^\"]*\n   {  
                      sprintf(error_msg, "Error: Multiple line string %s at line %d\n", yytext, lineno);
                      yyerror(error_msg);
                    }
\'[^']{2}   {  
                      sprintf(error_msg, "Error: Unfinished char %s at line %d\n", yytext, lineno);
                      yyerror(error_msg);
                    }

.               {
                  sprintf(error_msg, "Error: Illegal character %c at line %d\n", yytext[0], lineno); 
                  yyerror(error_msg);
                }

%%
