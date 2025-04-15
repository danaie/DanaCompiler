%{

#define T_eof   0
#define T_and   666
#define T_as    667
#define T_begin 668
#define T_break 669
#define T_byte  670
#define T_continue  671
#define T_decl  672
#define T_def   673
#define T_elif  674
#define T_else  675
#define T_end   676
#define T_exit  677
#define T_false 678
#define T_if    679
#define T_is    680
#define T_int   681
#define T_loop  682
#define T_not   683
#define T_or    684
#define T_ref   686
#define T_return 689
#define T_skip  690
#define T_true  691
#define T_var   692

#define T_const_int     700
#define T_const_char    701
#define T_id            702
#define T_const_string  703
#define T_neq           704
#define T_grEq          705
#define T_lesEq         706
#define T_assign        707
#define T_space         708
#define T_tab           709
#define T_newline       710

int lineno = 1;
int comment_depth = 0;
%}

D [0-9]
HEX [a-f0-9]
L [A-Za-z]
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
"def"           { return T_def; }
"elif"          { return T_elif; }
"else"          { return T_else; }
"end"           { return T_end; }
"exit"          { return T_exit; }
"false"         { return T_false; }
"if"            { return T_if; }
"is"            { return T_is; }
"int"           { return T_int; }
"loop"          { return T_loop; }
"not"           { return T_not; }
"or"            { return T_or; }
"ref"           { return T_ref; }
"return"        { return T_byte; }
"skip"          { return T_skip; }
"true"          { return T_true; }
"var"           { return T_var; }

{OP}  { return yytext[0]; }

"<>"            { return T_neq; }
"<="            { return T_lesEq; }
">="            { return T_grEq; }
":="            { return T_assign; }

{D}+            { return T_const_int; }

{L}({L}|{D}|\_)*  { return T_id; }

\n              { lineno ++; return T_newline; }
\t              { return T_tab; }
" "             { return T_space; }
\r+             { /* nothing */ }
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
                fprintf(stderr, "Error: Unfinished comment\n");
                exit(1);
              }
  .           { /* nothing */ }
}


'([^\'\\]|(\\"x"{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t|\\)'|''         { return T_const_char; }
\"([^\"\\]|(\\"x"{HEX}{HEX})|\\0|\\'|\\\"|\\\\|\\n|\\t|\\)*\"|\"\"    { return T_const_string; }

\"[^\"]*\n   {  
                      fprintf(stderr, "Error: Unfinished string %s at line %d\n", yytext, lineno);
                      exit(1);
                    }
\'[^']{2}   {  
                      fprintf(stderr, "Error: Unfinished char %s at line %d\n", yytext, lineno);
                      exit(1);
                    }

.               {fprintf(stderr, "Error: Illegal character %c at line %d\n", yytext[0], lineno); exit(1);}

%%

int main() {
  int token;
  do {
    token = yylex();
    printf("token = %d, lexeme = %s\n", token, yytext);
  } while (token != T_eof);
  return 0;
}
