

%{
#include <cstdio>
#include <cstdlib>
#include <string>
#include <iostream>
#include <sstream>
#include "lexer.hpp"
#include "errors.hpp"
#include "ast.hpp"
#include "symbol.hpp"
#include "location.hpp"


// #define YYLTYPE_IS_DECLARED 1
// typedef struct YYLTYPE {
//     int first_line;
//     int first_column;
//     int last_line;
//     int last_column;
// } YYLTYPE;

SymbolTable st;
Location last_token_loc = {0,0,0,0};
// YYLTYPE* current_ast_loc;
extern char *yytext;
int opt_mode;


%}



%define api.location.type {Location}


%define parse.error detailed
%define parse.lac full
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
    #include <string>
    #include "ast.hpp"
    #include "symbol.hpp"
    void yyerror(const Location&, const char*);
}


%union {
    Stmt *stmt;
    Expr *expr;
    Block *block;
    std::string* var;
    // Id *id;
    std::string* id;
    int num_int;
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


%code {

static std::string token_name(int token)
{
  switch (token)
  {
    case T_id:        return "identifier";
    case T_assign:    return ":=";
    case T_neq:       return "<>";
    case T_lesEq:     return "<=";
    case T_grEq:      return ">=";
    case T_and:        return "and";
    case T_as:         return "as";
    case T_begin:      return "begin";
    case T_break:      return "break";
    case T_byte:       return "byte";
    case T_continue:   return "continue";
    case T_decl:       return "decl";
    case T_def:        return "def";
    case T_elif:       return "elif";
    case T_else:       return "else";
    case T_end:        return "end";
    case T_exit:       return "exit";
    case T_false:      return "false";
    case T_if:         return "if";
    case T_is:         return "is";
    case T_int:        return "int";
    case T_loop:       return "loop";
    case T_not:        return "not";
    case T_or:         return "or";
    case T_ref:        return "ref";
    case T_return:     return  "return";
    case T_skip:       return "skip";
    case T_true:       return "true";
    case T_var:        return "var";
    case T_autoend:    return "autoend";
    case T_const_int:  return "Integer const";   
    case T_const_char: return "Character const";   
    case T_string_literal:  return "String literal";

    /* character tokens */
    case '+': return "'+'";
    case '-': return "'-'";
    case '*': return "'*'";
    case '/': return "'/'";
    case '%': return "'%'";
    case '(': return "'('";
    case ')': return "')'";
    case '[': return "'['";
    case ']': return "']'";
    case ':': return "':'";
    case ',': return "','";
    case '=': return "'='";
    case '<': return "'<'";
    case '>': return "'>'";
    case '!': return "'!'";
    case '&': return "'&'";
    case '|': return "'|'";

    default:
      return "";
  }
}
}


%%

program:
    func_def {
        //std::cout << "AST: " << *$1 << std::endl;

        $1->sem();
        $1->llvm_compile_and_dump(opt_mode);
        delete $1;}
;

func_def:
    "def" header local_def_plus block { $$ = new FuncDef(@$,$2,$4,$3); }
|   "def" header block { $$ = new FuncDef(@$,$2,$3); }
   
;

local_def_plus:
    local_def_plus local_def { $1->append($2); $$ = $1;}
|   local_def   { $$ = new LocalDefPlus(@$,$1); }
;

header:
      T_id "is" data_type ':' param_section { LValue* id = new LValue(@1, $1); $$ = new Header(@$,id,$3,$5); }
    | T_id "is" data_type   { LValue* id = new LValue(@1, $1); $$ = new Header(@$,id,$3); }
    | T_id ':' param_section    { LValue* id = new LValue(@1, $1); $$ = new Header(@$,id,$3); }
    | T_id  { LValue* id = new LValue(@1, $1); $$ = new Header(@$,id); }
;


param_section:
      param_section ',' fpar_def {$1->append($3); $$ = $1;}
    | fpar_def  { $$ = new ParamSection(@$,$1); }
;

fpar_def:
      id_plus "as" fpar_type    { $$ = new FParDef(@$,$1,$3); }
    | id_plus   { $$ = new FParDef(@$,$1); }
;

id_plus:
      id_plus T_id   { LValue* id = new LValue(@2, $2); $1->append(id); $$ = $1; }
    | T_id  { LValue* id = new LValue(@1, $1); $$ = new IdList(@$,id); }
;

data_type:
    "int"   { $$ = TYPE_int; }
|   "byte"  { $$ = TYPE_byte; }
;

type:
    data_type int_const_plus    { $$ = new Type(@$,$1,$2);}
|   data_type   { $$ = new Type(@$,$1); }
;

int_const_plus:
    int_const_plus '[' T_const_int ']' { $1->append(Const_int(@3,$3)); $$ = $1; }
|   '[' T_const_int ']' { $$ = new ConstIntPlus(@$,Const_int(@2,$2)); }
;

fpar_type:
    type    { $$ = new FParType(@$,$1); }
|   "ref" data_type { $$ = new FParType(@$,$2,true); }
|   data_type '[' ']' int_const_plus { $$ = new FParType(@$,$1,false,$4); }
|   data_type '[' ']' { $$ = new FParType(@$,$1,false); }
;

local_def:
    func_def    { $$ = $1; }
|   func_decl   { $$ = $1; }
|   var_def     { $$ = $1; }
;

func_decl:
    "decl" header   { $$ = new FuncDecl(@$,$2); }
;

var_def:
    "var" id_plus "is" type     { $$ = new VarDef(@$,$2,$4); }
;

proc_call:
    T_id { LValue* id = new LValue(@1, $1); $$ = new ProCall(@$,id); }
|   T_id ':' comma_expr { LValue* id = new LValue(@1, $1); $$ = new ProCall(@$,id, $3); }
;

stmt:
    "skip"      { $$ = new Skip(@$); }
|   l_value T_assign expr   { $$ = new Assign(@$,$1,$3); }
|   proc_call   { $$ = $1; }
|   "exit"      { $$ = new Exit(@$); }
|   "return" ':' expr { $$ = new Return(@$,$3); }
|   "if" cond ':' block elif_list { $$ = new If(@$,$2,$4,$5); }
|   "if" cond ':' block elif_list "else" ':' block { $$ = new If(@$,$2,$4, $5, $8); }
|   "loop" T_id ':' block   { LValue* id = new LValue(@2, $2); $$ = new Loop(@$,$4,id); }
|   "loop" ':' block { $$ = new Loop(@$,$3); }
|   "break" ':' T_id    { LValue* id = new LValue(@3, $3); $$ = new Break(@$,id); }
|   "break"     { $$ = new Break(@$); }
|   "continue" ':' T_id   { LValue* id = new LValue(@3, $3); $$ = new Continue(@$,id); }
|   "continue"   { $$ = new Continue(@$); }
;

elif_list:
   /* nothing */   { $$ = new Elif(@$); }
|    elif_list "elif" cond ':' block { $1->append($3,$5); } 
;

block:
    "begin" stmt_list "end" { $$ = $2; }
|   stmt_list T_autoend { $$ = $1;}
;

stmt_list:
    /* nothing */    { $$ = new Block(@$); }
|   stmt_list stmt   { $1->append($2); $$ = $1;}
;

comma_expr:
    expr  { $$ = new CommaExpr(@$,$1); }
|   comma_expr ',' expr  { $1->append($3); $$ = $1; }


func_call:
   T_id '(' comma_expr ')' { LValue* id = new LValue(@1, $1); $$ = new FunCall(@$,id, $3); }
|   T_id '(' ')' { LValue* id = new LValue(@1, $1); $$ = new FunCall(@$,id); }
;

l_value:
    T_id    { $$ = new LValue(@1, $1); }
|   T_string_literal    { $$ = new LValue(@$,$1,true); }
|   l_value '[' expr ']'    { $1->addDim($3); $$ = new LValueCall(@$,$1,$3); }
;

expr:
    T_const_int     { $$ = new Const_int(@$,$1); }
|   T_const_char    { $$ = new Const_char(@$,$1); }
|   l_value         { $$ = $1; }
|   func_call       { $$ = $1; }
|   '+' expr %prec UPLUS    { $$ = new UnOp(@$,$1,$2);}  
|   '-' expr %prec UMINS    { $$ = new UnOp(@$,$1,$2);}
|   expr '+' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '-' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '*' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '/' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '%' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   "true"      { $$ = new ConstBool(@$,true); }
|   "false"     { $$ = new ConstBool(@$,false); }
|   '!' expr %prec '!'  { $$ = new UnOp(@$,$1,$2);}
|   expr '&' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '|' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   '(' expr ')'    { $$ = $2; }

cond:
    expr            { $$ = $1; }
|   '(' cond ')'    { $$ = $2; }
|   T_not cond      { $$ = new UnOp(@$,$1,$2); }
|   cond T_and cond { $$ = new BinOp(@$,$1,$2,$3); }
|   cond T_or cond  { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '=' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr T_neq expr { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '<' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr '>' expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr T_lesEq expr   { $$ = new BinOp(@$,$1,$2,$3); }
|   expr T_grEq expr    { $$ = new BinOp(@$,$1,$2,$3); }
;

%%



void yyerror(const Location& loc, const char* s) {
    /* syntax_error(loc, s, yytext); */
    syntax_error(loc, s, token_name(yychar), yytext);
    
}



void yyerror(const char* msg) {
    syntax_error(last_token_loc, msg, token_name(yychar), yytext);
}

/* void yyerror(const char *msg) {
    fprintf(stderr,"%s\n",msg);
    exit(1);
} */

/* void yyerror(const Location& loc, const char* msg) {
    fprintf(stderr,
        "Error at %d:%d-%d:%d: %s\n",
        loc.first_line,
        loc.first_column,
        loc.last_line,
        loc.last_column,
        msg);
    exit(1);
}





void yyerror(const Location& loc, const std::string& msg) {
    std::cerr << "Error at "
              << loc.first_line << ":" << loc.first_column
              << "-"
              << loc.last_line << ":" << loc.last_column
              << ": "
              << msg
              << std::endl;
    exit(1);
}



void yyerror(const std::string& msg) {
    std::cerr << msg << std::endl;
    exit(1);
} */




int main (int argc, char* argv[]) {
    opt_mode = std::stoi(argv[1]);
    int result = yyparse();
    //if (result == 0) printf("Successfull sem.\n");
    return result;
}