%{
#include "lexer.hpp"
#include "errors.hpp"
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

extern Location last_token_loc;
extern std::string current_line;


#define YY_USER_ACTION                                      \
    yylloc.first_line = lineno;                             \
    yylloc.first_column = colno;                            \
    for (int i = 0; i < yyleng; i++) {                      \
        if (yytext[i] == '\n') {                            \
            lineno++;                                       \
            colno = 1;                                      \
            current_line.clear();                           \
        } else {                                            \
            current_line += yytext[i];                      \
            colno++;                                        \
        }                                                   \
    }                                                       \
    yylloc.last_line = lineno;                              \
    yylloc.last_column = colno - 1;                         \
    last_token_loc = yylloc;


// void yyerror(const char *msg);

%}

D     [0-9]
HEX   [A-Fa-f0-9]
L     [A-Za-z]
W     [ \t\r]
OP    [\+\-\*/\%\!\&\|=<>\(\)\[\]\,\:\;\.]

%option noyywrap
%option noinput
%option nounput
%x COMMENT

%%
%{
if (pending_autoends > 0) {
    pending_autoends--;
    
    // printf("PENDING AUTOEND AT LINE %d\n", lineno);
    return T_autoend;
}
%}


"and"           {  yylval.op[0] ='&'; yylval.op[1] = '&'; return T_and; }
"as"            {  return T_as; }
^{W}*"begin"    {  
                  // printf("line %d pop driver wh_c %d\n",lineno, drivers.top());
                  drivers.pop();
                  // printf("BEGIN BLOCK STARTS\n");
                  begin_block.top() = true;
                  // if (begin_block.top()) printf("BEGIN BLOCK STARTS NOW\n");
                  return T_begin; }

"begin"    {  
                  // printf("line %d pop driver wh_c %d\n",lineno, drivers.top());
                  drivers.pop();
                  // printf("BEGIN BLOCK STARTS\n");
                  begin_block.top() = true;
                  // if (begin_block.top()) printf("BEGIN BLOCK STARTS NOW\n");
                  return T_begin; }

"break"         {  return T_break; }
"byte"          {  return T_byte; }
"continue"      {  return T_continue; }
"decl"          {  return T_decl; }

"def"           {  
                  drivers.push(white_counter);
                  begin_block.push(false);                   
                  // printf("line %d pushed driver def wh_c %d\n",lineno, white_counter);
                  return T_def; }

"elif"          { 
                  drivers.push(white_counter);
                  begin_block.push(false);
                  // printf("line %d pushed driver elif wh_c %d\n",lineno, white_counter);
                  return T_elif; }

"else"          { 
                  drivers.push(white_counter); 
                  begin_block.push(false);
                  // printf("line %d pushed driver else wh_c %d\n",lineno, white_counter);
                  return T_else; }

"end"           {  begin_block.pop(); return T_end; }
"exit"          {  return T_exit; }
"false"         {  return T_false; }
"'\\x00'"         {  return T_false; }

"if"            {  
                  drivers.push(white_counter);
                  begin_block.push(false);
                  // printf("line %d pushed driver if wh_c %d\n",lineno, white_counter);
                  return T_if; }

"is"            {  return T_is; }
"int"           {  return T_int; }

"loop"          {  
                  drivers.push(white_counter);
                  begin_block.push(false);                   
                  // printf("line %d pushed driver loop wh_c %d\n",lineno, white_counter); 
                  return T_loop; }
                  
"not"           {  yylval.op[0] ='!'; yylval.op[1] = '='; return T_not; }
"or"            {  yylval.op[0] ='|'; yylval.op[1] = '|'; return T_or; }
"ref"           {  return T_ref; }
"return"        {  return T_return; }
"skip"          {  return T_skip; }
"true"          {  return T_true; }
"'\\x01'"        {  return T_true; }

"var"           {  return T_var; }

"<>"            {  yylval.op[0] =yytext[0];yylval.op[1] =yytext[1];  return T_neq; }
"<="            {  yylval.op[0] =yytext[0];yylval.op[1] =yytext[1]; return T_lesEq; }
">="            {  yylval.op[0] =yytext[0];yylval.op[1] =yytext[1]; return T_grEq; }
":="            {  yylval.op[0] =yytext[0];yylval.op[1] =yytext[1]; return T_assign; }
{OP}            {  yylval.op[0] =yytext[0];yylval.op[1] = '\0'; return yytext[0]; }

{D}+            {  yylval.num_int = (int)atoi(yytext); return T_const_int; }

{L}({L}|{D}|_)* {  yylval.id = new std::string(yytext); return T_id; }

#.*             { /* comment until end of line */ }

<INITIAL>"(*"   { comment_depth = 1; BEGIN(COMMENT); }

<COMMENT>"(*"   { comment_depth++; }
<COMMENT>"*)"   {
                    comment_depth--;
                    if (comment_depth == 0) BEGIN(INITIAL);
                }
<COMMENT>\n     { /*lineno++; colno = 1;*/ }
<COMMENT><<EOF>> {
                    lexical_error(lineno,colno,yytext, "Unfinished comment");
                }
<COMMENT>.      {  /*colno++;  consume comment content */ }

^{W}+\n         { /*lineno++; colno = 1;*/ white_counter = 0; }
\n              { /*lineno++; colno = 1;*/ white_counter = 0; }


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
                    
                    pending_autoends--; 
                    // printf("AUTOEND AT LINE %d\n", lineno);
                    return T_autoend;
                }
            }


{W}+            { /*colno += yyleng;*/ /* skip whitespace */ }

'([^\'\\]|(\\x{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t)'  {  
                                                            /*yylval.char_byte = yytext[1]; return T_const_char;*/ 
                                                            char result;
                                                            if (yytext[1] != '\\') {
                                                                /* simple char like 'a' */
                                                                result = yytext[1];
                                                            } 
                                                            else {
                                                                /* escaped sequence */
                                                                switch (yytext[2]) {
                                                                    case 'n': result = '\n'; break;
                                                                    case 't': result = '\t'; break;
                                                                    case '0': result = '\0'; break;
                                                                    case '\\': result = '\\'; break;
                                                                    case '\'': result = '\''; break;
                                                                    case '\"': result = '\"'; break;
                                                                    case 'x': {
                                                                        /* hex escape \xHH */
                                                                        char hex[3];
                                                                        hex[0] = yytext[3];
                                                                        hex[1] = yytext[4];
                                                                        hex[2] = '\0';
                                                                        result = (char) strtol(hex, NULL, 16);
                                                                        break;
                                                                    }
                                                                    default:
                                                                        fprintf(stderr, "Invalid escape sequence\n");
                                                                        exit(1);
                                                                }
                                                            }
                                                                yylval.char_byte = result;
                                                                return T_const_char;
                                                                
                                                            }
\"([^\"\\]|(\\x{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t)*\"    {  
                                                                std::string raw(yytext);
                                                                yylval.var = new std::string(raw.substr(1, raw.length() - 2));
                                                                return T_string_literal; 
                                                            }

\"[^\"]*\n      {
                    lexical_error(lineno,colno,yytext, "Multiline string not allowed");
                }

\'[^']{2}       {
                    lexical_error(lineno,colno,yytext, "Invalid character literal");
                }

<INITIAL><<EOF>> {
                if (pending_autoends > 0) {
                    pending_autoends--;
                    
                    // printf("EOF AUTOEND AT LINE %d\n", lineno);
                    return T_autoend;
                }

                if (!drivers.empty()) {
                    drivers.pop();
                    
                    // printf("EOF AUTOEND AT LINE %d\n", lineno);
                    return T_autoend;
                }

                return 0;
            }



.               {
                    lexical_error(lineno,colno,yytext, "Illegal character");
                }

%%

