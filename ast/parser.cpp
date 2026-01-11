/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 3 "parser.y"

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


#line 93 "parser.cpp"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_T_and = 3,                      /* "and"  */
  YYSYMBOL_T_as = 4,                       /* "as"  */
  YYSYMBOL_T_begin = 5,                    /* "begin"  */
  YYSYMBOL_T_break = 6,                    /* "break"  */
  YYSYMBOL_T_byte = 7,                     /* "byte"  */
  YYSYMBOL_T_continue = 8,                 /* "continue"  */
  YYSYMBOL_T_decl = 9,                     /* "decl"  */
  YYSYMBOL_T_def = 10,                     /* "def"  */
  YYSYMBOL_T_elif = 11,                    /* "elif"  */
  YYSYMBOL_T_else = 12,                    /* "else"  */
  YYSYMBOL_T_end = 13,                     /* "end"  */
  YYSYMBOL_T_exit = 14,                    /* "exit"  */
  YYSYMBOL_T_false = 15,                   /* "false"  */
  YYSYMBOL_T_if = 16,                      /* "if"  */
  YYSYMBOL_T_is = 17,                      /* "is"  */
  YYSYMBOL_T_int = 18,                     /* "int"  */
  YYSYMBOL_T_loop = 19,                    /* "loop"  */
  YYSYMBOL_T_not = 20,                     /* "not"  */
  YYSYMBOL_T_or = 21,                      /* "or"  */
  YYSYMBOL_T_ref = 22,                     /* "ref"  */
  YYSYMBOL_T_return = 23,                  /* "return"  */
  YYSYMBOL_T_skip = 24,                    /* "skip"  */
  YYSYMBOL_T_true = 25,                    /* "true"  */
  YYSYMBOL_T_var = 26,                     /* "var"  */
  YYSYMBOL_T_const_int = 27,               /* T_const_int  */
  YYSYMBOL_T_const_char = 28,              /* T_const_char  */
  YYSYMBOL_T_id = 29,                      /* T_id  */
  YYSYMBOL_T_string_literal = 30,          /* T_string_literal  */
  YYSYMBOL_T_neq = 31,                     /* T_neq  */
  YYSYMBOL_T_grEq = 32,                    /* T_grEq  */
  YYSYMBOL_T_lesEq = 33,                   /* T_lesEq  */
  YYSYMBOL_T_assign = 34,                  /* T_assign  */
  YYSYMBOL_T_autoend = 35,                 /* T_autoend  */
  YYSYMBOL_36_ = 36,                       /* '='  */
  YYSYMBOL_37_ = 37,                       /* '<'  */
  YYSYMBOL_38_ = 38,                       /* '>'  */
  YYSYMBOL_39_ = 39,                       /* '+'  */
  YYSYMBOL_40_ = 40,                       /* '-'  */
  YYSYMBOL_41_ = 41,                       /* '|'  */
  YYSYMBOL_42_ = 42,                       /* '*'  */
  YYSYMBOL_43_ = 43,                       /* '/'  */
  YYSYMBOL_44_ = 44,                       /* '%'  */
  YYSYMBOL_45_ = 45,                       /* '&'  */
  YYSYMBOL_46_ = 46,                       /* '!'  */
  YYSYMBOL_UMINS = 47,                     /* UMINS  */
  YYSYMBOL_UPLUS = 48,                     /* UPLUS  */
  YYSYMBOL_49_ = 49,                       /* ':'  */
  YYSYMBOL_50_ = 50,                       /* ','  */
  YYSYMBOL_51_ = 51,                       /* '['  */
  YYSYMBOL_52_ = 52,                       /* ']'  */
  YYSYMBOL_53_ = 53,                       /* '('  */
  YYSYMBOL_54_ = 54,                       /* ')'  */
  YYSYMBOL_YYACCEPT = 55,                  /* $accept  */
  YYSYMBOL_program = 56,                   /* program  */
  YYSYMBOL_func_def = 57,                  /* func_def  */
  YYSYMBOL_local_def_plus = 58,            /* local_def_plus  */
  YYSYMBOL_header = 59,                    /* header  */
  YYSYMBOL_param_section = 60,             /* param_section  */
  YYSYMBOL_fpar_def = 61,                  /* fpar_def  */
  YYSYMBOL_id_plus = 62,                   /* id_plus  */
  YYSYMBOL_data_type = 63,                 /* data_type  */
  YYSYMBOL_type = 64,                      /* type  */
  YYSYMBOL_int_const_plus = 65,            /* int_const_plus  */
  YYSYMBOL_fpar_type = 66,                 /* fpar_type  */
  YYSYMBOL_local_def = 67,                 /* local_def  */
  YYSYMBOL_func_decl = 68,                 /* func_decl  */
  YYSYMBOL_var_def = 69,                   /* var_def  */
  YYSYMBOL_proc_call = 70,                 /* proc_call  */
  YYSYMBOL_stmt = 71,                      /* stmt  */
  YYSYMBOL_elif_list = 72,                 /* elif_list  */
  YYSYMBOL_block = 73,                     /* block  */
  YYSYMBOL_stmt_list = 74,                 /* stmt_list  */
  YYSYMBOL_comma_expr = 75,                /* comma_expr  */
  YYSYMBOL_func_call = 76,                 /* func_call  */
  YYSYMBOL_l_value = 77,                   /* l_value  */
  YYSYMBOL_expr = 78,                      /* expr  */
  YYSYMBOL_cond = 79                       /* cond  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  6
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   217

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  55
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  87
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  158

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   292


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    46,     2,     2,     2,    44,    45,     2,
      53,    54,    42,    39,    50,    40,     2,    43,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    49,     2,
      37,    36,    38,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    51,     2,    52,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,    41,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    47,    48
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   131,   131,   138,   139,   144,   145,   149,   150,   151,
     152,   157,   158,   162,   163,   167,   168,   172,   173,   177,
     178,   182,   183,   187,   188,   189,   190,   194,   195,   196,
     200,   204,   208,   209,   213,   214,   215,   216,   217,   218,
     219,   220,   221,   222,   223,   224,   225,   229,   230,   234,
     235,   239,   240,   244,   245,   249,   250,   254,   255,   256,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,   272,   273,   274,   275,   276,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   289
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "\"and\"", "\"as\"",
  "\"begin\"", "\"break\"", "\"byte\"", "\"continue\"", "\"decl\"",
  "\"def\"", "\"elif\"", "\"else\"", "\"end\"", "\"exit\"", "\"false\"",
  "\"if\"", "\"is\"", "\"int\"", "\"loop\"", "\"not\"", "\"or\"",
  "\"ref\"", "\"return\"", "\"skip\"", "\"true\"", "\"var\"",
  "T_const_int", "T_const_char", "T_id", "T_string_literal", "T_neq",
  "T_grEq", "T_lesEq", "T_assign", "T_autoend", "'='", "'<'", "'>'", "'+'",
  "'-'", "'|'", "'*'", "'/'", "'%'", "'&'", "'!'", "UMINS", "UPLUS", "':'",
  "','", "'['", "']'", "'('", "')'", "$accept", "program", "func_def",
  "local_def_plus", "header", "param_section", "fpar_def", "id_plus",
  "data_type", "type", "int_const_plus", "fpar_type", "local_def",
  "func_decl", "var_def", "proc_call", "stmt", "elif_list", "block",
  "stmt_list", "comma_expr", "func_call", "l_value", "expr", "cond", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-57)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-58)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
       8,    -8,    23,   -57,     0,    59,   -57,    12,    -3,   -57,
      -8,    -3,   -57,    59,   -57,   -57,   -57,   -57,   110,   -57,
     -57,   -17,   -57,    20,   -57,    51,   130,   -57,    -7,   -57,
     -57,    29,    32,   -57,    74,   -18,    41,   -57,    16,   -57,
     -57,   -57,   -57,    37,    -3,    -3,   101,   -57,   -57,    12,
      53,    62,   -57,    74,   -57,   -57,   -57,    42,    82,    82,
      82,    74,   -57,    45,   151,     4,    56,    95,    82,    82,
      82,    82,    20,   -57,    12,    55,   -57,   -57,    64,   -57,
     -57,   -57,   -57,    33,    82,   -57,   -57,   -57,   125,     3,
      82,    82,    82,    82,    82,    82,    82,    82,    82,    82,
      82,    82,    82,    74,    74,    95,    95,   -57,   172,    67,
     172,   172,   158,   -57,   -19,    79,    98,   -57,   -34,   132,
     -57,   -57,   172,   172,   172,   172,   172,   172,   162,   162,
     162,   -57,   -57,   -57,   -57,   -57,   128,   -57,   -57,    82,
     -57,    80,    64,   120,   -57,    65,   172,   -57,    79,    85,
      74,    99,   -57,    26,    95,    95,   -57,   -57
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     2,    10,    51,     1,     0,     0,    51,
       0,     0,    27,    51,     6,    28,    29,     4,     0,    18,
      17,     8,    16,     9,    12,    14,     0,    30,     0,     5,
       3,    44,    46,    37,     0,     0,     0,    34,    32,    58,
      50,    36,    52,     0,     0,     0,     0,    15,    49,     0,
       0,     0,    72,     0,    71,    60,    61,    57,     0,     0,
       0,     0,    63,    62,    77,     0,     0,    51,     0,     0,
       0,     0,     7,    11,     0,    20,    23,    13,    20,    31,
      43,    45,    79,     0,     0,    64,    65,    73,    77,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    51,    51,    42,    38,    33,
      53,    35,     0,    24,     0,    19,     0,    56,     0,     0,
      76,    78,    83,    87,    86,    82,    84,    85,    66,    67,
      75,    68,    69,    70,    74,    80,    81,    47,    41,     0,
      59,     0,    26,     0,    55,    39,    54,    22,    25,     0,
       0,     0,    21,     0,    51,    51,    40,    48
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -57,   -57,   150,   -57,   141,   108,   133,   144,    10,   131,
      39,   -57,   195,   -57,   -57,   -57,   -57,   -57,   -13,   176,
     126,   -57,    48,   -56,   -52
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,    12,    13,     5,    23,    24,    25,    21,    76,
     115,    77,    14,    15,    16,    41,    42,   145,    17,    18,
     109,    62,    63,    64,    65
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      30,    82,    85,    86,    87,    88,   103,   103,   141,    89,
      49,    66,   108,   110,   111,   112,   139,     7,     1,    19,
     144,     4,    47,     6,   104,   104,    22,   110,   119,   103,
      20,    67,    44,   142,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   104,    52,     8,
     -57,   135,   136,   105,   107,    46,    75,   121,    54,    78,
      55,    56,    57,    39,     9,    69,    43,   -57,    10,     1,
      45,    70,    58,    59,    43,   155,   150,   151,    50,    60,
      47,    51,    80,   146,   113,    11,    84,   117,    71,    52,
      68,    81,   137,   138,    53,    83,    71,    52,   153,    54,
       9,    55,    56,    57,    39,   106,   114,    54,    19,    55,
      56,    57,    39,    58,    59,   116,    31,   139,    32,    20,
      60,    58,    59,    74,    33,   141,    34,    61,    60,    35,
     143,   103,   147,    36,    37,    84,    31,   152,    32,    38,
      39,   156,   157,    48,    33,    40,    34,   149,   154,    35,
       3,    27,    72,    36,    37,    28,    90,    91,    92,    38,
      39,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,    96,    97,    98,    99,   100,   101,   102,    73,   120,
      79,   148,    90,    91,    92,    26,   120,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,    96,    97,    98,
      99,   100,   101,   102,    99,   100,   101,   102,    29,   118,
     140,    96,    97,    98,    99,   100,   101,   102
};

static const yytype_uint8 yycheck[] =
{
      13,    53,    58,    59,    60,    61,     3,     3,    27,    61,
      17,    29,    68,    69,    70,    71,    50,    17,    10,     7,
      54,    29,    29,     0,    21,    21,    29,    83,    84,     3,
      18,    49,    49,    52,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,    21,    15,    49,
      34,   103,   104,    49,    67,     4,    46,    54,    25,    49,
      27,    28,    29,    30,     5,    49,    18,    51,     9,    10,
      50,    34,    39,    40,    26,    49,    11,    12,    49,    46,
      29,    49,    29,   139,    74,    26,    53,    54,    51,    15,
      49,    29,   105,   106,    20,    53,    51,    15,   150,    25,
       5,    27,    28,    29,    30,    49,    51,    25,     7,    27,
      28,    29,    30,    39,    40,    51,     6,    50,     8,    18,
      46,    39,    40,    22,    14,    27,    16,    53,    46,    19,
      51,     3,    52,    23,    24,    53,     6,    52,     8,    29,
      30,   154,   155,    13,    14,    35,    16,    27,    49,    19,
       0,    10,    44,    23,    24,    11,    31,    32,    33,    29,
      30,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    39,    40,    41,    42,    43,    44,    45,    45,    54,
      49,   142,    31,    32,    33,     9,    54,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    39,    40,    41,
      42,    43,    44,    45,    42,    43,    44,    45,    13,    83,
      52,    39,    40,    41,    42,    43,    44,    45
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    10,    56,    57,    29,    59,     0,    17,    49,     5,
       9,    26,    57,    58,    67,    68,    69,    73,    74,     7,
      18,    63,    29,    60,    61,    62,    74,    59,    62,    67,
      73,     6,     8,    14,    16,    19,    23,    24,    29,    30,
      35,    70,    71,    77,    49,    50,     4,    29,    13,    17,
      49,    49,    15,    20,    25,    27,    28,    29,    39,    40,
      46,    53,    76,    77,    78,    79,    29,    49,    49,    49,
      34,    51,    60,    61,    22,    63,    64,    66,    63,    64,
      29,    29,    79,    53,    53,    78,    78,    78,    78,    79,
      31,    32,    33,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,     3,    21,    49,    49,    73,    78,    75,
      78,    78,    78,    63,    51,    65,    51,    54,    75,    78,
      54,    54,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    78,    78,    78,    78,    79,    79,    73,    73,    50,
      52,    27,    52,    51,    54,    72,    78,    52,    65,    27,
      11,    12,    52,    79,    49,    49,    73,    73
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    55,    56,    57,    57,    58,    58,    59,    59,    59,
      59,    60,    60,    61,    61,    62,    62,    63,    63,    64,
      64,    65,    65,    66,    66,    66,    66,    67,    67,    67,
      68,    69,    70,    70,    71,    71,    71,    71,    71,    71,
      71,    71,    71,    71,    71,    71,    71,    72,    72,    73,
      73,    74,    74,    75,    75,    76,    76,    77,    77,    77,
      78,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    79,    79,    79,
      79,    79,    79,    79,    79,    79,    79,    79
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     4,     3,     2,     1,     5,     3,     3,
       1,     3,     1,     3,     1,     2,     1,     1,     1,     2,
       1,     4,     3,     1,     2,     4,     3,     1,     1,     1,
       2,     4,     1,     3,     1,     3,     1,     1,     3,     5,
       8,     4,     3,     3,     1,     3,     1,     0,     5,     3,
       2,     0,     2,     1,     3,     4,     3,     1,     1,     4,
       1,     1,     1,     1,     2,     2,     3,     3,     3,     3,
       3,     1,     1,     2,     3,     3,     3,     1,     3,     2,
       3,     3,     3,     3,     3,     3,     3,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: func_def  */
#line 131 "parser.y"
             { 
        (yyvsp[0].localDef)->sem();
        // std::cout << "AST: " << *$1 << std::endl;
        delete (yyvsp[0].localDef);}
#line 1665 "parser.cpp"
    break;

  case 3: /* func_def: "def" header local_def_plus block  */
#line 138 "parser.y"
                                      { current_ast_loc = &(yyloc); (yyval.localDef) = new FuncDef((yyvsp[-2].header),(yyvsp[0].block),(yyvsp[-1].localDefPlus)); }
#line 1671 "parser.cpp"
    break;

  case 4: /* func_def: "def" header block  */
#line 139 "parser.y"
                       { current_ast_loc = &(yyloc); (yyval.localDef) = new FuncDef((yyvsp[-1].header),(yyvsp[0].block)); }
#line 1677 "parser.cpp"
    break;

  case 5: /* local_def_plus: local_def_plus local_def  */
#line 144 "parser.y"
                             { current_ast_loc = &(yyloc); (yyvsp[-1].localDefPlus)->append((yyvsp[0].localDef)); (yyval.localDefPlus) = (yyvsp[-1].localDefPlus);}
#line 1683 "parser.cpp"
    break;

  case 6: /* local_def_plus: local_def  */
#line 145 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.localDefPlus) = new LocalDefPlus((yyvsp[0].localDef)); }
#line 1689 "parser.cpp"
    break;

  case 7: /* header: T_id "is" data_type ':' param_section  */
#line 149 "parser.y"
                                            { current_ast_loc = &(yyloc); (yyval.header) = new Header((yyvsp[-4].id),(yyvsp[-2].dataType),(yyvsp[0].param_section)); }
#line 1695 "parser.cpp"
    break;

  case 8: /* header: T_id "is" data_type  */
#line 150 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.header) = new Header((yyvsp[-2].id),(yyvsp[0].dataType)); }
#line 1701 "parser.cpp"
    break;

  case 9: /* header: T_id ':' param_section  */
#line 151 "parser.y"
                                { current_ast_loc = &(yyloc); (yyval.header) = new Header((yyvsp[-2].id),(yyvsp[0].param_section)); }
#line 1707 "parser.cpp"
    break;

  case 10: /* header: T_id  */
#line 152 "parser.y"
            { current_ast_loc = &(yyloc); (yyval.header) = new Header((yyvsp[0].id)); }
#line 1713 "parser.cpp"
    break;

  case 11: /* param_section: param_section ',' fpar_def  */
#line 157 "parser.y"
                                 {current_ast_loc = &(yyloc); (yyvsp[-2].param_section)->append((yyvsp[0].fpar_def)); (yyval.param_section) = (yyvsp[-2].param_section);}
#line 1719 "parser.cpp"
    break;

  case 12: /* param_section: fpar_def  */
#line 158 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.param_section) = new ParamSection((yyvsp[0].fpar_def)); }
#line 1725 "parser.cpp"
    break;

  case 13: /* fpar_def: id_plus "as" fpar_type  */
#line 162 "parser.y"
                                { current_ast_loc = &(yyloc); (yyval.fpar_def) = new FParDef((yyvsp[-2].idList),(yyvsp[0].fParType)); }
#line 1731 "parser.cpp"
    break;

  case 14: /* fpar_def: id_plus  */
#line 163 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.fpar_def) = new FParDef((yyvsp[0].idList)); }
#line 1737 "parser.cpp"
    break;

  case 15: /* id_plus: id_plus T_id  */
#line 167 "parser.y"
                     { current_ast_loc = &(yyloc); (yyvsp[-1].idList)->append((yyvsp[0].id)); (yyval.idList) = (yyvsp[-1].idList); }
#line 1743 "parser.cpp"
    break;

  case 16: /* id_plus: T_id  */
#line 168 "parser.y"
            { current_ast_loc = &(yyloc); (yyval.idList) = new IdList((yyvsp[0].id)); }
#line 1749 "parser.cpp"
    break;

  case 17: /* data_type: "int"  */
#line 172 "parser.y"
            { current_ast_loc = &(yyloc); (yyval.dataType) = TYPE_int; }
#line 1755 "parser.cpp"
    break;

  case 18: /* data_type: "byte"  */
#line 173 "parser.y"
            { current_ast_loc = &(yyloc); (yyval.dataType) = TYPE_byte; }
#line 1761 "parser.cpp"
    break;

  case 19: /* type: data_type int_const_plus  */
#line 177 "parser.y"
                                { current_ast_loc = &(yyloc); (yyval.type) = new Type((yyvsp[-1].dataType),(yyvsp[0].intConstPlus));}
#line 1767 "parser.cpp"
    break;

  case 20: /* type: data_type  */
#line 178 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.type) = new Type((yyvsp[0].dataType)); }
#line 1773 "parser.cpp"
    break;

  case 21: /* int_const_plus: int_const_plus '[' T_const_int ']'  */
#line 182 "parser.y"
                                       { current_ast_loc = &(yyloc); (yyvsp[-3].intConstPlus)->append((yyvsp[-1].num_int)); (yyval.intConstPlus) = (yyvsp[-3].intConstPlus); }
#line 1779 "parser.cpp"
    break;

  case 22: /* int_const_plus: '[' T_const_int ']'  */
#line 183 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.intConstPlus) = new ConstIntPlus((yyvsp[-1].num_int)); }
#line 1785 "parser.cpp"
    break;

  case 23: /* fpar_type: type  */
#line 187 "parser.y"
            { current_ast_loc = &(yyloc); (yyval.fParType) = new FParType((yyvsp[0].type)); }
#line 1791 "parser.cpp"
    break;

  case 24: /* fpar_type: "ref" data_type  */
#line 188 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.fParType) = new FParType((yyvsp[0].dataType),true); }
#line 1797 "parser.cpp"
    break;

  case 25: /* fpar_type: data_type '[' ']' int_const_plus  */
#line 189 "parser.y"
                                     { current_ast_loc = &(yyloc); (yyval.fParType) = new FParType((yyvsp[-3].dataType),false,(yyvsp[0].intConstPlus)); }
#line 1803 "parser.cpp"
    break;

  case 26: /* fpar_type: data_type '[' ']'  */
#line 190 "parser.y"
                      { current_ast_loc = &(yyloc); (yyval.fParType) = new FParType((yyvsp[-2].dataType),false); }
#line 1809 "parser.cpp"
    break;

  case 27: /* local_def: func_def  */
#line 194 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.localDef) = (yyvsp[0].localDef); }
#line 1815 "parser.cpp"
    break;

  case 28: /* local_def: func_decl  */
#line 195 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.localDef) = (yyvsp[0].localDef); }
#line 1821 "parser.cpp"
    break;

  case 29: /* local_def: var_def  */
#line 196 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.localDef) = (yyvsp[0].localDef); }
#line 1827 "parser.cpp"
    break;

  case 30: /* func_decl: "decl" header  */
#line 200 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.localDef) = new FuncDecl((yyvsp[0].header)); }
#line 1833 "parser.cpp"
    break;

  case 31: /* var_def: "var" id_plus "is" type  */
#line 204 "parser.y"
                                { current_ast_loc = &(yyloc); (yyval.localDef) = new VarDef((yyvsp[-2].idList),(yyvsp[0].type)); }
#line 1839 "parser.cpp"
    break;

  case 32: /* proc_call: T_id  */
#line 208 "parser.y"
         { current_ast_loc = &(yyloc); (yyval.stmt) = new ProCall((yyvsp[0].id)); }
#line 1845 "parser.cpp"
    break;

  case 33: /* proc_call: T_id ':' comma_expr  */
#line 209 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.stmt) = new ProCall((yyvsp[-2].id), (yyvsp[0].comma_expr)); }
#line 1851 "parser.cpp"
    break;

  case 34: /* stmt: "skip"  */
#line 213 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.stmt) = new Skip(); }
#line 1857 "parser.cpp"
    break;

  case 35: /* stmt: l_value T_assign expr  */
#line 214 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.stmt) = new Assign((yyvsp[-2].lValue),(yyvsp[0].expr)); }
#line 1863 "parser.cpp"
    break;

  case 36: /* stmt: proc_call  */
#line 215 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.stmt) = (yyvsp[0].stmt); }
#line 1869 "parser.cpp"
    break;

  case 37: /* stmt: "exit"  */
#line 216 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.stmt) = new Exit(); }
#line 1875 "parser.cpp"
    break;

  case 38: /* stmt: "return" ':' expr  */
#line 217 "parser.y"
                      { current_ast_loc = &(yyloc); (yyval.stmt) = new Return((yyvsp[0].expr)); }
#line 1881 "parser.cpp"
    break;

  case 39: /* stmt: "if" cond ':' block elif_list  */
#line 218 "parser.y"
                                  { current_ast_loc = &(yyloc); (yyval.stmt) = new If((yyvsp[-3].expr),(yyvsp[-1].block),(yyvsp[0].elif)); }
#line 1887 "parser.cpp"
    break;

  case 40: /* stmt: "if" cond ':' block elif_list "else" ':' block  */
#line 219 "parser.y"
                                                   { current_ast_loc = &(yyloc); (yyval.stmt) = new If((yyvsp[-6].expr),(yyvsp[-4].block), (yyvsp[-3].elif), (yyvsp[0].block)); }
#line 1893 "parser.cpp"
    break;

  case 41: /* stmt: "loop" T_id ':' block  */
#line 220 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.stmt) = new Loop((yyvsp[0].block),(yyvsp[-2].id)); }
#line 1899 "parser.cpp"
    break;

  case 42: /* stmt: "loop" ':' block  */
#line 221 "parser.y"
                     { current_ast_loc = &(yyloc); (yyval.stmt) = new Loop((yyvsp[0].block)); }
#line 1905 "parser.cpp"
    break;

  case 43: /* stmt: "break" ':' T_id  */
#line 222 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.stmt) = new Break((yyvsp[0].id)); }
#line 1911 "parser.cpp"
    break;

  case 44: /* stmt: "break"  */
#line 223 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.stmt) = new Break(); }
#line 1917 "parser.cpp"
    break;

  case 45: /* stmt: "continue" ':' T_id  */
#line 224 "parser.y"
                          { current_ast_loc = &(yyloc); (yyval.stmt) = new Continue((yyvsp[0].id)); }
#line 1923 "parser.cpp"
    break;

  case 46: /* stmt: "continue"  */
#line 225 "parser.y"
                 { current_ast_loc = &(yyloc); (yyval.stmt) = new Continue(); }
#line 1929 "parser.cpp"
    break;

  case 47: /* elif_list: %empty  */
#line 229 "parser.y"
                   { (yyval.elif) = new Elif(); }
#line 1935 "parser.cpp"
    break;

  case 48: /* elif_list: elif_list "elif" cond ':' block  */
#line 230 "parser.y"
                                     { current_ast_loc = &(yyloc); (yyvsp[-4].elif)->append((yyvsp[-2].expr),(yyvsp[0].block)); }
#line 1941 "parser.cpp"
    break;

  case 49: /* block: "begin" stmt_list "end"  */
#line 234 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.block) = (yyvsp[-1].block); }
#line 1947 "parser.cpp"
    break;

  case 50: /* block: stmt_list T_autoend  */
#line 235 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.block) = (yyvsp[-1].block);}
#line 1953 "parser.cpp"
    break;

  case 51: /* stmt_list: %empty  */
#line 239 "parser.y"
                     { (yyval.block) = new Block(); }
#line 1959 "parser.cpp"
    break;

  case 52: /* stmt_list: stmt_list stmt  */
#line 240 "parser.y"
                     { current_ast_loc = &(yyloc); (yyvsp[-1].block)->append((yyvsp[0].stmt)); (yyval.block) = (yyvsp[-1].block);}
#line 1965 "parser.cpp"
    break;

  case 53: /* comma_expr: expr  */
#line 244 "parser.y"
          { current_ast_loc = &(yyloc); (yyval.comma_expr) = new CommaExpr((yyvsp[0].expr)); }
#line 1971 "parser.cpp"
    break;

  case 54: /* comma_expr: comma_expr ',' expr  */
#line 245 "parser.y"
                         { current_ast_loc = &(yyloc); (yyvsp[-2].comma_expr)->append((yyvsp[0].expr)); (yyval.comma_expr) = (yyvsp[-2].comma_expr); }
#line 1977 "parser.cpp"
    break;

  case 55: /* func_call: T_id '(' comma_expr ')'  */
#line 249 "parser.y"
                           { current_ast_loc = &(yyloc); (yyval.expr) = new FunCall((yyvsp[-3].id), (yyvsp[-1].comma_expr)); }
#line 1983 "parser.cpp"
    break;

  case 56: /* func_call: T_id '(' ')'  */
#line 250 "parser.y"
                 { current_ast_loc = &(yyloc); (yyval.expr) = new FunCall((yyvsp[-2].id)); }
#line 1989 "parser.cpp"
    break;

  case 57: /* l_value: T_id  */
#line 254 "parser.y"
            { current_ast_loc = &(yyloc); (yyval.lValue) = (yyvsp[0].id); }
#line 1995 "parser.cpp"
    break;

  case 58: /* l_value: T_string_literal  */
#line 255 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.lValue) = new Const_string((yyvsp[0].var)); }
#line 2001 "parser.cpp"
    break;

  case 59: /* l_value: l_value '[' expr ']'  */
#line 256 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.lValue) = new Array((yyvsp[-3].lValue),(yyvsp[-1].expr)); }
#line 2007 "parser.cpp"
    break;

  case 60: /* expr: T_const_int  */
#line 260 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new Const_int((yyvsp[0].num_int)); }
#line 2013 "parser.cpp"
    break;

  case 61: /* expr: T_const_char  */
#line 261 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new Const_char((yyvsp[0].char_byte)); }
#line 2019 "parser.cpp"
    break;

  case 62: /* expr: l_value  */
#line 262 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = (yyvsp[0].lValue); }
#line 2025 "parser.cpp"
    break;

  case 63: /* expr: func_call  */
#line 263 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = (yyvsp[0].expr); }
#line 2031 "parser.cpp"
    break;

  case 64: /* expr: '+' expr  */
#line 264 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.expr) = new UnOp((yyvsp[-1].op),(yyvsp[0].expr));}
#line 2037 "parser.cpp"
    break;

  case 65: /* expr: '-' expr  */
#line 265 "parser.y"
                            { current_ast_loc = &(yyloc); (yyval.expr) = new UnOp((yyvsp[-1].op),(yyvsp[0].expr));}
#line 2043 "parser.cpp"
    break;

  case 66: /* expr: expr '+' expr  */
#line 266 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2049 "parser.cpp"
    break;

  case 67: /* expr: expr '-' expr  */
#line 267 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2055 "parser.cpp"
    break;

  case 68: /* expr: expr '*' expr  */
#line 268 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2061 "parser.cpp"
    break;

  case 69: /* expr: expr '/' expr  */
#line 269 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2067 "parser.cpp"
    break;

  case 70: /* expr: expr '%' expr  */
#line 270 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2073 "parser.cpp"
    break;

  case 71: /* expr: "true"  */
#line 271 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.expr) = new ConstBool(true); }
#line 2079 "parser.cpp"
    break;

  case 72: /* expr: "false"  */
#line 272 "parser.y"
                { current_ast_loc = &(yyloc); (yyval.expr) = new ConstBool(false); }
#line 2085 "parser.cpp"
    break;

  case 73: /* expr: '!' expr  */
#line 273 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.expr) = new UnOp((yyvsp[-1].op),(yyvsp[0].expr));}
#line 2091 "parser.cpp"
    break;

  case 74: /* expr: expr '&' expr  */
#line 274 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2097 "parser.cpp"
    break;

  case 75: /* expr: expr '|' expr  */
#line 275 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2103 "parser.cpp"
    break;

  case 76: /* expr: '(' expr ')'  */
#line 276 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = (yyvsp[-1].expr); }
#line 2109 "parser.cpp"
    break;

  case 77: /* cond: expr  */
#line 279 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = (yyvsp[0].expr); }
#line 2115 "parser.cpp"
    break;

  case 78: /* cond: '(' cond ')'  */
#line 280 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = (yyvsp[-1].expr); }
#line 2121 "parser.cpp"
    break;

  case 79: /* cond: "not" cond  */
#line 281 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new UnOp((yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2127 "parser.cpp"
    break;

  case 80: /* cond: cond "and" cond  */
#line 282 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2133 "parser.cpp"
    break;

  case 81: /* cond: cond "or" cond  */
#line 283 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2139 "parser.cpp"
    break;

  case 82: /* cond: expr '=' expr  */
#line 284 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2145 "parser.cpp"
    break;

  case 83: /* cond: expr T_neq expr  */
#line 285 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2151 "parser.cpp"
    break;

  case 84: /* cond: expr '<' expr  */
#line 286 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2157 "parser.cpp"
    break;

  case 85: /* cond: expr '>' expr  */
#line 287 "parser.y"
                    { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2163 "parser.cpp"
    break;

  case 86: /* cond: expr T_lesEq expr  */
#line 288 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2169 "parser.cpp"
    break;

  case 87: /* cond: expr T_grEq expr  */
#line 289 "parser.y"
                        { current_ast_loc = &(yyloc); (yyval.expr) = new BinOp((yyvsp[-2].expr),(yyvsp[-1].op),(yyvsp[0].expr)); }
#line 2175 "parser.cpp"
    break;


#line 2179 "parser.cpp"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 292 "parser.y"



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
