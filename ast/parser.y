

%{
#include <cstdio>
#include <cstdlib>
#include <string>
#include "lexer.hpp"
#include "ast.hpp"
#include "symbol.hpp"

#define YYLTYPE_IS_DECLARED 1
typedef struct YYLTYPE {
    int first_line;
    int first_column;
    int last_line;
    int last_column;
} YYLTYPE;

SymbolTable st;
YYLTYPE* current_ast_loc;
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

%code requires {
    #include <string>
    #include <vector>
    #include "ast.hpp"
    #include "symbol.hpp"
}


%union {
    Stmt *stmt;
    Expr *expr;
    Block *block;
    std::string* var;
    Id *id;
    short int num_int;
    unsigned char char_byte;
    char op[2];
    IdList *idList;
    Type *type;
    Header *header;
    Elif *elif;
    LocalDef *localDef;
    //MultiDArray *multiDa;
    FParDef *fpar_def;
    CommaExpr *comma_expr;
    LocalDefPlus *localDefPlus;
    ParamSection *param_section;
    DataType dataType;
    FParType *fParType;
    ConstIntPlus *intConstPlus;
    LValue* lValue;
}

%token<num_int> T_const_int     
%token<char_byte> T_const_char    
%token<id> T_id            
%token<var> T_string_literal  
%token T_neq           
%token T_grEq          
%token T_lesEq         
%token T_assign      

%token T_autoend


%left<op> T_or
%left<op> T_and
%nonassoc<op> T_not 
%nonassoc<op> '=' T_neq '<' '>' T_lesEq T_grEq 
%left<op> '+' '-' '|'
%left<op> '*' '/' '%' '&'
%nonassoc<op> '!' UMINS UPLUS

%expect 2

%type<stmt> stmt proc_call
%type<expr> expr cond func_call 
%type<lValue> l_value
%type<intConstPlus> int_const_plus
%type<block> stmt_list block
%type<idList> id_plus
%type<dataType> data_type
%type<type> type 
%type<fParType> fpar_type 
%type<localDef> func_decl var_def func_def local_def
%type<localDefPlus> local_def_plus
%type<elif> elif_list
//%type<multiDa> int_const_plus
%type<fpar_def> fpar_def 
%type<param_section> param_section
%type<header> header
%type<comma_expr> comma_expr

%%

program:
    func_def { 
        $1->sem();
        // std::cout << "AST: " << *$1 << std::endl;
        delete $1;}
;

func_def:
    "def" header local_def_plus block { current_ast_loc = &@$; $$ = new FuncDef($2,$4,$3); }
|   "def" header block { current_ast_loc = &@$; $$ = new FuncDef($2,$3); }
   
;

local_def_plus:
    local_def_plus local_def { current_ast_loc = &@$; $1->append($2); $$ = $1;}
|   local_def   { current_ast_loc = &@$; $$ = new LocalDefPlus($1); }
;

header:
      T_id "is" data_type ':' param_section { current_ast_loc = &@$; $$ = new Header($1,$3,$5); }
    | T_id "is" data_type   { current_ast_loc = &@$; $$ = new Header($1,$3); }
    | T_id ':' param_section    { current_ast_loc = &@$; $$ = new Header($1,$3); }
    | T_id  { current_ast_loc = &@$; $$ = new Header($1); }
;


param_section:
      param_section ',' fpar_def {current_ast_loc = &@$; $1->append($3); $$ = $1;}
    | fpar_def  { current_ast_loc = &@$; $$ = new ParamSection($1); }
;

fpar_def:
      id_plus "as" fpar_type    { current_ast_loc = &@$; $$ = new FParDef($1,$3); }
    | id_plus   { current_ast_loc = &@$; $$ = new FParDef($1); }
;

id_plus:
      id_plus T_id   { current_ast_loc = &@$; $1->append($2); $$ = $1; }
    | T_id  { current_ast_loc = &@$; $$ = new IdList($1); }
;

data_type:
    "int"   { current_ast_loc = &@$; $$ = TYPE_int; }
|   "byte"  { current_ast_loc = &@$; $$ = TYPE_byte; }
;

type:
    data_type int_const_plus    { current_ast_loc = &@$; $$ = new Type($1,$2);}
|   data_type   { current_ast_loc = &@$; $$ = new Type($1); }
;

int_const_plus:
    int_const_plus '[' T_const_int ']' { current_ast_loc = &@$; $1->append($3); $$ = $1; }
|   '[' T_const_int ']' { current_ast_loc = &@$; $$ = new ConstIntPlus($2); }
;

fpar_type:
    type    { current_ast_loc = &@$; $$ = new FParType($1); }
|   "ref" data_type { current_ast_loc = &@$; $$ = new FParType($2,true); }
|   data_type '[' ']' int_const_plus { current_ast_loc = &@$; $$ = new FParType($1,false,$4); }
|   data_type '[' ']' { current_ast_loc = &@$; $$ = new FParType($1,false); }
;

local_def:
    func_def    { current_ast_loc = &@$; $$ = $1; }
|   func_decl   { current_ast_loc = &@$; $$ = $1; }
|   var_def     { current_ast_loc = &@$; $$ = $1; }
;

func_decl:
    "decl" header   { current_ast_loc = &@$; $$ = new FuncDecl($2); }
;

var_def:
    "var" id_plus "is" type     { current_ast_loc = &@$; $$ = new VarDef($2,$4); }
;

proc_call:
    T_id { current_ast_loc = &@$; $$ = new ProCall($1); }
|   T_id ':' comma_expr { current_ast_loc = &@$; $$ = new ProCall($1, $3); }
;

stmt:
    "skip"      { current_ast_loc = &@$; $$ = new Skip(); }
|   l_value T_assign expr   { current_ast_loc = &@$; $$ = new Assign($1,$3); }
|   proc_call   { current_ast_loc = &@$; $$ = $1; }
|   "exit"      { current_ast_loc = &@$; $$ = new Exit(); }
|   "return" ':' expr { current_ast_loc = &@$; $$ = new Return($3); }
|   "if" cond ':' block elif_list { current_ast_loc = &@$; $$ = new If($2,$4,$5); }
|   "if" cond ':' block elif_list "else" ':' block { current_ast_loc = &@$; $$ = new If($2,$4, $5, $8); }
|   "loop" T_id ':' block   { current_ast_loc = &@$; $$ = new Loop($4,$2); }
|   "loop" ':' block { current_ast_loc = &@$; $$ = new Loop($3); }
|   "break" ':' T_id    { current_ast_loc = &@$; $$ = new Break($3); }
|   "break"     { current_ast_loc = &@$; $$ = new Break(); }
|   "continue" ':' T_id   { current_ast_loc = &@$; $$ = new Continue($3); }
|   "continue"   { current_ast_loc = &@$; $$ = new Continue(); }
;

elif_list:
   /* nothing */   { $$ = new Elif(); }
|    elif_list "elif" cond ':' block { current_ast_loc = &@$; $1->append($3,$5); } 
;

block:
    "begin" stmt_list "end" { current_ast_loc = &@$; $$ = $2; }
|   stmt_list T_autoend { current_ast_loc = &@$; $$ = $1;}
;

stmt_list:
    /* nothing */    { $$ = new Block(); }
|   stmt_list stmt   { current_ast_loc = &@$; $1->append($2); $$ = $1;}
;

comma_expr:
    expr  { current_ast_loc = &@$; $$ = new CommaExpr($1); }
|   comma_expr ',' expr  { current_ast_loc = &@$; $1->append($3); $$ = $1; }


func_call:
   T_id '(' comma_expr ')' { current_ast_loc = &@$; $$ = new FunCall($1, $3); }
|   T_id '(' ')' { current_ast_loc = &@$; $$ = new FunCall($1); }
;

l_value:
    T_id    { current_ast_loc = &@$; $$ = $1; }
|   T_string_literal    { current_ast_loc = &@$; $$ = new Const_string($1); }
|   l_value '[' expr ']'    { current_ast_loc = &@$; $$ = new Array($1,$3); }
;

expr:
    T_const_int     { current_ast_loc = &@$; $$ = new Const_int($1); }
|   T_const_char    { current_ast_loc = &@$; $$ = new Const_char($1); }
|   l_value         { current_ast_loc = &@$; $$ = $1; }
|   func_call       { current_ast_loc = &@$; $$ = $1; }
|   '+' expr %prec UPLUS    { current_ast_loc = &@$; $$ = new UnOp($1,$2);}  
|   '-' expr %prec UMINS    { current_ast_loc = &@$; $$ = new UnOp($1,$2);}
|   expr '+' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '-' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '*' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '/' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '%' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   "true"      { current_ast_loc = &@$; $$ = new ConstBool(true); }
|   "false"     { current_ast_loc = &@$; $$ = new ConstBool(false); }
|   '!' expr %prec '!'  { current_ast_loc = &@$; $$ = new UnOp($1,$2);}
|   expr '&' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '|' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   '(' expr ')'    { current_ast_loc = &@$; $$ = $2; }

cond:
    expr            { current_ast_loc = &@$; $$ = $1; }
|   '(' cond ')'    { current_ast_loc = &@$; $$ = $2; }
|   T_not cond      { current_ast_loc = &@$; $$ = new UnOp($1,$2); }
|   cond T_and cond { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   cond T_or cond  { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '=' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr T_neq expr { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '<' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr '>' expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr T_lesEq expr   { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
|   expr T_grEq expr    { current_ast_loc = &@$; $$ = new BinOp($1,$2,$3); }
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

    /* if (yytext && *yytext)
        fprintf(stderr, "  near token: '%s'\n", yytext); */
}

void yyerror(const char *msg) {
    /* extern YYLTYPE yylloc; */
    yyerror(current_ast_loc, msg);
    exit(1);
}


int main () {
    int result = yyparse();
    if (result == 0) printf("Success.\n");
    return result;
}