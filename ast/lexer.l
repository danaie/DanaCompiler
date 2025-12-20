%{
#include "lexer.hpp"
#include "parser.hpp"
#include "ast.hpp"
#include <stack>
#include <string>

#define T_eof 0

int comment_depth = 0;
char error_msg[256];

int indent_depth = 0;
int white_counter = 0;

std::stack<bool> begin_block; // keep if current block is begin

std::stack<int> drivers; // keeps white_counter of drivers

int lineno = 1;
int colno = 1;

int pending_autoends = 0;

#define SET_YYLLOC() \
    yylloc.first_line = lineno; \
    yylloc.first_column = colno; \
    yylloc.last_line = lineno; \
    yylloc.last_column = colno + yyleng - 1

void yyerror(const char *msg);

%}

D     [0-9]
HEX   [A-Fa-f0-9]
L     [A-Za-z]
W     [ \t\r]
ESC   [\\\'\"]
OP    [\+\-\*/\%\!\&\|=<>\(\)\[\]\,\:\;\.]

%option noyywrap
%x COMMENT

%%
%{
if (pending_autoends > 0) {
    pending_autoends--;
    SET_YYLLOC();
    // printf("PENDING AUTOEND AT LINE %d\n", lineno);
    return T_autoend;
}
%}


"and"           { SET_YYLLOC(); yylval.op[0] ='&'; yylval.op[1] = '&'; return T_and; }
"as"            { SET_YYLLOC(); return T_as; }
^{W}*"begin"    { SET_YYLLOC(); 
                  // printf("line %d pop driver wh_c %d\n",lineno, drivers.top());
                  drivers.pop();
                  // printf("BEGIN BLOCK STARTS\n");
                  begin_block.top() = true;
                  // if (begin_block.top()) printf("BEGIN BLOCK STARTS NOW\n");
                  return T_begin; }

"begin"    { SET_YYLLOC(); 
                  // printf("line %d pop driver wh_c %d\n",lineno, drivers.top());
                  drivers.pop();
                  // printf("BEGIN BLOCK STARTS\n");
                  begin_block.top() = true;
                  // if (begin_block.top()) printf("BEGIN BLOCK STARTS NOW\n");
                  return T_begin; }

"break"         { SET_YYLLOC(); return T_break; }
"byte"          { SET_YYLLOC(); return T_byte; }
"continue"      { SET_YYLLOC(); return T_continue; }
"decl"          { SET_YYLLOC(); return T_decl; }

"def"           { SET_YYLLOC(); 
                  drivers.push(white_counter);
                  begin_block.push(false);                   
                  // printf("line %d pushed driver def wh_c %d\n",lineno, white_counter);
                  return T_def; }

"elif"          { SET_YYLLOC();
                  drivers.push(white_counter);
                  begin_block.push(false);
                  // printf("line %d pushed driver elif wh_c %d\n",lineno, white_counter);
                  return T_elif; }

"else"          { SET_YYLLOC();
                  drivers.push(white_counter); 
                  begin_block.push(false);
                  // printf("line %d pushed driver else wh_c %d\n",lineno, white_counter);
                  return T_else; }

"end"           { SET_YYLLOC(); begin_block.pop(); return T_end; }
"exit"          { SET_YYLLOC(); return T_exit; }
"false"         { SET_YYLLOC(); return T_false; }

"if"            { SET_YYLLOC(); 
                  drivers.push(white_counter);
                  begin_block.push(false);
                  // printf("line %d pushed driver if wh_c %d\n",lineno, white_counter);
                  return T_if; }

"is"            { SET_YYLLOC(); return T_is; }
"int"           { SET_YYLLOC(); return T_int; }

"loop"          { SET_YYLLOC(); 
                  drivers.push(white_counter);
                  begin_block.push(false);                   
                  // printf("line %d pushed driver loop wh_c %d\n",lineno, white_counter); 
                  return T_loop; }
                  
"not"           { SET_YYLLOC(); yylval.op[0] ='!'; yylval.op[1] = '='; return T_not; }
"or"            { SET_YYLLOC(); yylval.op[0] ='|'; yylval.op[1] = '|'; return T_or; }
"ref"           { SET_YYLLOC(); return T_ref; }
"return"        { SET_YYLLOC(); return T_return; }
"skip"          { SET_YYLLOC(); return T_skip; }
"true"          { SET_YYLLOC(); return T_true; }
"var"           { SET_YYLLOC(); return T_var; }

"<>"            { SET_YYLLOC(); yylval.op[0] =yytext[0];yylval.op[1] =yytext[1];  return T_neq; }
"<="            { SET_YYLLOC(); yylval.op[0] =yytext[0];yylval.op[1] =yytext[1]; return T_lesEq; }
">="            { SET_YYLLOC(); yylval.op[0] =yytext[0];yylval.op[1] =yytext[1]; return T_grEq; }
":="            { SET_YYLLOC(); yylval.op[0] =yytext[0];yylval.op[1] =yytext[1]; return T_assign; }
{OP}            { SET_YYLLOC(); yylval.op[0] =yytext[0];yylval.op[1] = '\0'; return yytext[0]; }

{D}+            { SET_YYLLOC(); yylval.num_int = (short int)atoi(yytext); return T_const_int; }

{L}({L}|{D}|_)* { SET_YYLLOC(); yylval.id = new Id(new std::string(yytext)); return T_id; }

#.*             { /* comment until end of line */ }

<INITIAL>"(*"   { comment_depth = 1; BEGIN(COMMENT); }

<COMMENT>"(*"   { comment_depth++; }
<COMMENT>"*)"   {
                    comment_depth--;
                    if (comment_depth == 0) BEGIN(INITIAL);
                }
<COMMENT>\n     { lineno++; colno = 1; }
<COMMENT><<EOF>> {
                    snprintf(error_msg, sizeof(error_msg),
                             "Error: Unfinished comment at line %d", lineno);
                    yyerror(error_msg);
                }
<COMMENT>.      { /* consume comment content */ }

^{W}+\n         { lineno++; colno = 1; white_counter = 0; }
\n              { lineno++; colno = 1; white_counter = 0; }


^{W}+           {
                white_counter = 0;
                for (int i = 0; i < yyleng; i++) {
                    if (yytext[i] == ' ') white_counter++;
                    else if (yytext[i] == '\t') white_counter += 4;
                }
                // printf("line %d white_counter = %d\n", lineno, white_counter);

                pending_autoends = 0;
                while (!drivers.empty() && !begin_block.top() && white_counter <= drivers.top()) {
                    drivers.pop();
                    pending_autoends++;
                }

                if (pending_autoends > 0) {
                    SET_YYLLOC();
                    pending_autoends--; 
                    // printf("AUTOEND AT LINE %d\n", lineno);
                    return T_autoend;
                }
            }


{W}+            { colno += yyleng; /* skip whitespace */ }

'([^\'\\]|(\\x{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t)'  { SET_YYLLOC(); yylval.char_byte = yytext[1]; return T_const_char; }
\"([^\"\\]|(\\x{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t)*\"  { SET_YYLLOC(); yylval.var = new std::string(yytext); return T_string_literal; }

\"[^\"]*\n      {
                    snprintf(error_msg, sizeof(error_msg),
                             "Error: Multiline string not allowed at line %d", lineno);
                    yyerror(error_msg);
                }

\'[^']{2}       {
                    snprintf(error_msg, sizeof(error_msg),
                             "Error: Invalid character literal at line %d", lineno);
                    yyerror(error_msg);
                }

<INITIAL><<EOF>> {
                if (pending_autoends > 0) {
                    pending_autoends--;
                    SET_YYLLOC();
                    // printf("EOF AUTOEND AT LINE %d\n", lineno);
                    return T_autoend;
                }

                if (!drivers.empty()) {
                    drivers.pop();
                    SET_YYLLOC();
                    // printf("EOF AUTOEND AT LINE %d\n", lineno);
                    return T_autoend;
                }

                return 0;
            }



.               {
                    snprintf(error_msg, sizeof(error_msg),
                             "Error: Illegal character '%c' at line %d, column %d",
                             yytext[0], lineno, colno);
                    yyerror(error_msg);
                }

%%

