/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_HPP_INCLUDED
# define YY_YY_PARSER_HPP_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 46 "parser.y"

    #include <string>
    #include <vector>
    #include "ast.hpp"
    #include "symbol.hpp"

#line 56 "parser.hpp"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    T_and = 258,                   /* "and"  */
    T_as = 259,                    /* "as"  */
    T_begin = 260,                 /* "begin"  */
    T_break = 261,                 /* "break"  */
    T_byte = 262,                  /* "byte"  */
    T_continue = 263,              /* "continue"  */
    T_decl = 264,                  /* "decl"  */
    T_def = 265,                   /* "def"  */
    T_elif = 266,                  /* "elif"  */
    T_else = 267,                  /* "else"  */
    T_end = 268,                   /* "end"  */
    T_exit = 269,                  /* "exit"  */
    T_false = 270,                 /* "false"  */
    T_if = 271,                    /* "if"  */
    T_is = 272,                    /* "is"  */
    T_int = 273,                   /* "int"  */
    T_loop = 274,                  /* "loop"  */
    T_not = 275,                   /* "not"  */
    T_or = 276,                    /* "or"  */
    T_ref = 277,                   /* "ref"  */
    T_return = 278,                /* "return"  */
    T_skip = 279,                  /* "skip"  */
    T_true = 280,                  /* "true"  */
    T_var = 281,                   /* "var"  */
    T_const_int = 282,             /* T_const_int  */
    T_const_char = 283,            /* T_const_char  */
    T_id = 284,                    /* T_id  */
    T_string_literal = 285,        /* T_string_literal  */
    T_neq = 286,                   /* T_neq  */
    T_grEq = 287,                  /* T_grEq  */
    T_lesEq = 288,                 /* T_lesEq  */
    T_assign = 289,                /* T_assign  */
    T_autoend = 290,               /* T_autoend  */
    UMINS = 291,                   /* UMINS  */
    UPLUS = 292                    /* UPLUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 54 "parser.y"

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

#line 135 "parser.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_PARSER_HPP_INCLUDED  */
