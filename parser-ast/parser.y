%{
#include <cstdio>
#include <cstdlib>
#include "lexer.hpp"


extern int lineno;
extern char *yytext;

%}

%define parse.error verbose
%locations



%token T_and   "and"
%token T_as    "as"
%token T_begin "begin"
%token T_break "break"
%token T_byte  "byte"
%token T_continue  "continue"
%token T_decl  "decl"
%token T_def   "def"
%token T_elif  "elif"
%token T_else  "else"
%token T_end   "end"
%token T_exit  "exit"
%token T_false "false"
%token T_if    "if"
%token T_is    "is"
%token T_int   "int"
%token T_loop  "loop"
%token T_not   "not"
%token T_or    "or"
%token T_ref   "ref"
%token T_return "return"
%token T_skip  "skip"
%token T_true  "true"
%token T_var   "var"

%token T_const_int     
%token T_const_char    
%token T_id            
%token T_string_literal  
%token T_neq           
%token T_grEq          
%token T_lesEq         
%token T_assign      

%token T_autoend


%left "or"
%left "and"
%nonassoc "not" 
%nonassoc '=' T_neq '<' '>' T_lesEq T_grEq 
%left '+' '-' '|'
%left '*' '/' '%' '&'
%nonassoc '!' UMINS UPLUS

%%

program:
    func_def
;

func_def:
    "def" header local_def_plus block 
|   "def" header block 
   
;

local_def_plus:
    local_def local_def_plus
|   local_def
;

header: 
    T_id "is" data_type ':' fpar_def comma_fpar_def_plus 
|   T_id "is" data_type ':' fpar_def
|   T_id ':' fpar_def comma_fpar_def_plus
|   T_id
|   T_id ':' id_plus "as" fpar_type
|   T_id ':' id_plus
|   T_id "is" data_type
;

comma_fpar_def_plus:
    ',' fpar_def comma_fpar_def_plus
|   ',' fpar_def
;

fpar_def:
   id_plus "as" fpar_type
|   id_plus
;

id_plus:
    T_id 
|   T_id id_plus
;

data_type:
    "int"
|   "byte"
;

type:
    data_type int_const_plus
|   data_type
;

int_const_plus:
    '[' T_const_int ']' int_const_plus
|   '[' T_const_int ']' 
;

fpar_type:
    type
|   "ref" data_type 
|   data_type '[' ']' int_const_plus
|   data_type '[' ']' 
;

local_def:
    func_def
|   func_decl
|   var_def
;

func_decl:
    "decl" header
;

var_def:
    "var" id_plus "is" type
;

proc_call:
    T_id 
|   T_id ':' expr comma_expr_plus
|   T_id ':' expr 
;

stmt:
    "skip"
|   l_value T_assign expr
|   "var" id_plus "is" type
|   proc_call
|   func_def
|   "exit"
|   "return" ':' expr
|   "if" cond ':' block elif_plus
|   "if" cond ':' block 
|   "if" cond ':' block elif_plus "else" ':' block
|   "if" cond ':' block "else" ':' block
|   "loop" T_id ':' block 
|   "loop" ':' block 
|   "break" ':' T_id
|   "break"   
|   "continue" ':' T_id
|   "continue"   
;

elif_plus:
    "elif" cond ':' block elif_plus
|   "elif" cond ':' block 
;

block:
    "begin" stmt_plus "end"
| stmt_plus T_autoend
;

stmt_plus:
    stmt stmt_plus
|   stmt
;

comma_expr_plus:
    ',' expr comma_expr_plus
|   ',' expr 
;

func_call:
    T_id '(' expr comma_expr_plus ')'
|   T_id '(' expr ')'
|   T_id '(' ')'
;

l_value:
    T_id
|   T_string_literal
|   l_value '[' expr ']'
;

expr:
    T_const_int
|   T_const_char
|   l_value
|   func_call
|   '+' expr %prec UPLUS
|   '-' expr %prec UMINS
|   expr '+' expr
|   expr '-' expr
|   expr '*' expr
|   expr '/' expr
|   expr '%' expr
|   "true"
|   "false"
|   '!' expr %prec '!'
|   expr '&' expr
|   expr '|' expr
|   '(' expr ')'

cond:
    expr
|   '(' cond ')'
|   "not" cond
|   cond "and" cond
|   cond "not" cond
|   cond "or" cond
|   expr '=' expr
|   expr T_neq expr
|   expr '<' expr
|   expr '>' expr
|   expr T_lesEq expr
|   expr T_grEq expr
;

%%


/*void yyerror(const char *msg) {
    fprintf(stderr, "Syntax error at line %d near '%s': %s\n", lineno, yytext, msg);
    exit(1);
}*/

void yyerror(YYLTYPE *loc, const char *msg) {
    fprintf(stderr,
            "\nSyntax error at line %d, column %d: %s\n",
            loc->first_line,
            loc->first_column,
            msg);

    if (yytext && *yytext)
        fprintf(stderr, "  near token: '%s'\n", yytext);
}

void yyerror(const char *msg) {
    extern YYLTYPE yylloc;
    yyerror(&yylloc, msg);
}


int main () {
    int result = yyparse();
    if (result == 0) printf("Success.\n");
    return result;
}