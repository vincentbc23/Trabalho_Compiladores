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
#line 1 "parser.y"

/*--------------------------- Includes & Externs ---------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Variáveis externas vindas do Flex (lexer) */
extern int yylex();
extern int yylineno;
extern int column_number;
extern char* yytext;
extern FILE *yyin;
extern FILE *yyout;
extern int yyleng;
extern int lexical_errors;

/* Cada variável tem nome, tipo e nível de escopo */
typedef struct {
    char *name;
    char *type;
    int scope;
} Symbol;

/* Tabela usada como pilha: o escopo mais interno fica no final */
Symbol table[1000];
int symbols = 0;

/* Escopo atual */
int current_scope = 0;

/* Tipo da declaração que está sendo lida */
char *current_type;

void insert(char *name);
int search(char *name);
void open_scope(void);
void close_scope(void);
void show_scope(void);

/* Quantidade de erros semânticos encontrados */
int semantic_errors = 0;

/* Tipos das expressões: 'i' (int), 'f' (float) e 'e' (erro) */
void check_declared(char *name);
char get_type(char *name);
char arith_type(char a, char b);

/* Instruções geradas, uma por posição */
char code[5000][1000];   
int code_lines = 0;

/* Número do próximo temporário e do próximo rótulo */
int temps = 1, labels = 1;

/* Guarda uma instrução do código intermediário */
#define gen(...) do { \
    if (code_lines < 5000 && semantic_errors == 0) { \
        sprintf(code[code_lines], __VA_ARGS__); \
        code_lines++; \
    } \
} while (0)

char *new_temp(void);
int new_label(void);
char *get_addr(char *name);
char *widen(char *addr, char from, char to);
char *gen_binary(char *op, char *a1, char t1, char *a2, char t2);
void show_code(void);

/* Posição da variável que recebe a atribuição (usada na mensagem de erro) */
int assign_line;
int assign_column;

/* Função de erro exigida pelo Bison */
void yyerror(const char *s);

/* Quantidade de erros sintáticos encontrados */
int syntax_errors = 0;


#line 152 "parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IF = 3,                         /* IF  */
  YYSYMBOL_ELSE = 4,                       /* ELSE  */
  YYSYMBOL_WHILE = 5,                      /* WHILE  */
  YYSYMBOL_PRINT = 6,                      /* PRINT  */
  YYSYMBOL_READ = 7,                       /* READ  */
  YYSYMBOL_TYPE = 8,                       /* TYPE  */
  YYSYMBOL_ID = 9,                         /* ID  */
  YYSYMBOL_NUM_INT = 10,                   /* NUM_INT  */
  YYSYMBOL_NUM_FLOAT = 11,                 /* NUM_FLOAT  */
  YYSYMBOL_RELOP = 12,                     /* RELOP  */
  YYSYMBOL_PLUS = 13,                      /* PLUS  */
  YYSYMBOL_MINUS = 14,                     /* MINUS  */
  YYSYMBOL_MULT = 15,                      /* MULT  */
  YYSYMBOL_DIV = 16,                       /* DIV  */
  YYSYMBOL_MOD = 17,                       /* MOD  */
  YYSYMBOL_ASSIGN = 18,                    /* ASSIGN  */
  YYSYMBOL_AND = 19,                       /* AND  */
  YYSYMBOL_OR = 20,                        /* OR  */
  YYSYMBOL_NOT = 21,                       /* NOT  */
  YYSYMBOL_SEMI = 22,                      /* SEMI  */
  YYSYMBOL_COMMA = 23,                     /* COMMA  */
  YYSYMBOL_LPAREN = 24,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 25,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 26,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 27,                    /* RBRACE  */
  YYSYMBOL_YYACCEPT = 28,                  /* $accept  */
  YYSYMBOL_program = 29,                   /* program  */
  YYSYMBOL_declarations = 30,              /* declarations  */
  YYSYMBOL_declaration = 31,               /* declaration  */
  YYSYMBOL_32_1 = 32,                      /* $@1  */
  YYSYMBOL_id_list = 33,                   /* id_list  */
  YYSYMBOL_statements = 34,                /* statements  */
  YYSYMBOL_statement = 35,                 /* statement  */
  YYSYMBOL_other_stmt = 36,                /* other_stmt  */
  YYSYMBOL_block_stmt = 37,                /* block_stmt  */
  YYSYMBOL_38_2 = 38,                      /* $@2  */
  YYSYMBOL_assign_stmt = 39,               /* assign_stmt  */
  YYSYMBOL_40_3 = 40,                      /* $@3  */
  YYSYMBOL_if_cond = 41,                   /* if_cond  */
  YYSYMBOL_if_else = 42,                   /* if_else  */
  YYSYMBOL_while_begin = 43,               /* while_begin  */
  YYSYMBOL_while_cond = 44,                /* while_cond  */
  YYSYMBOL_matched_stmt = 45,              /* matched_stmt  */
  YYSYMBOL_open_stmt = 46,                 /* open_stmt  */
  YYSYMBOL_print_stmt = 47,                /* print_stmt  */
  YYSYMBOL_read_stmt = 48,                 /* read_stmt  */
  YYSYMBOL_49_4 = 49,                      /* $@4  */
  YYSYMBOL_expr = 50,                      /* expr  */
  YYSYMBOL_and_expr = 51,                  /* and_expr  */
  YYSYMBOL_relop_expr = 52,                /* relop_expr  */
  YYSYMBOL_add_expr = 53,                  /* add_expr  */
  YYSYMBOL_mult_expr = 54,                 /* mult_expr  */
  YYSYMBOL_unary_expr = 55,                /* unary_expr  */
  YYSYMBOL_factor = 56                     /* factor  */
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
typedef yytype_int8 yy_state_t;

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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   88

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  28
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  29
/* YYNRULES -- Number of rules.  */
#define YYNRULES  56
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  98

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   282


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
      25,    26,    27
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   115,   115,   120,   121,   126,   126,   127,   132,   133,
     139,   140,   141,   142,   147,   148,   153,   154,   155,   156,
     161,   161,   166,   166,   180,   185,   190,   195,   200,   201,
     202,   207,   208,   209,   215,   220,   220,   226,   227,   232,
     233,   238,   239,   244,   245,   246,   251,   252,   254,   266,
     271,   272,   273,   278,   279,   280,   281
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "IF", "ELSE", "WHILE",
  "PRINT", "READ", "TYPE", "ID", "NUM_INT", "NUM_FLOAT", "RELOP", "PLUS",
  "MINUS", "MULT", "DIV", "MOD", "ASSIGN", "AND", "OR", "NOT", "SEMI",
  "COMMA", "LPAREN", "RPAREN", "LBRACE", "RBRACE", "$accept", "program",
  "declarations", "declaration", "$@1", "id_list", "statements",
  "statement", "other_stmt", "block_stmt", "$@2", "assign_stmt", "$@3",
  "if_cond", "if_else", "while_begin", "while_cond", "matched_stmt",
  "open_stmt", "print_stmt", "read_stmt", "$@4", "expr", "and_expr",
  "relop_expr", "add_expr", "mult_expr", "unary_expr", "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-49)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-6)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -49,    16,    24,   -49,     1,   -49,     8,     3,    46,   -19,
      14,   -49,    37,    45,   -49,   -49,   -49,   -49,   -49,   -49,
      30,    30,    49,   -49,   -49,   -49,   -49,   -49,   -49,    19,
     -49,   -49,    36,    36,    53,    56,   -49,   -49,    71,   -49,
     -49,    36,    30,   -49,    67,   -49,   -49,   -49,    36,    36,
      36,    28,    59,    65,    58,    50,   -49,   -49,    29,   -49,
      36,    24,   -49,    38,   -49,   -49,   -49,   -49,   -49,    39,
      36,   -49,    36,    36,    36,    36,    36,    36,    36,    57,
      55,    48,    17,   -49,   -49,    59,    65,    58,    50,    50,
     -49,   -49,   -49,   -49,    60,   -49,   -49,   -49
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       4,     0,    13,     1,     0,     3,     0,     0,     0,     0,
       0,    26,     0,     0,    22,    20,    10,    30,    17,    16,
       0,     0,     0,    14,    15,    18,    19,     7,     8,     0,
      11,    12,     0,     0,     0,     0,     4,    31,    14,    28,
      32,     0,     0,     6,     0,    54,    55,    56,     0,     0,
       0,     0,    38,    40,    42,    45,    49,    52,     0,    35,
       0,    13,    25,     0,    29,    33,     9,    51,    50,     0,
       0,    24,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    27,    53,    37,    39,    41,    43,    44,
      46,    47,    48,    34,     0,    23,    21,    36
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -49,   -49,    47,   -49,   -49,   -49,    20,    64,   -49,    76,
     -49,   -49,   -49,   -49,   -49,   -49,   -49,   -15,    -2,   -49,
     -49,   -49,   -29,    18,    15,    13,   -23,   -48,   -49
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,     5,     8,    29,     6,    16,    17,    18,
      36,    19,    35,    20,    21,    22,    42,    23,    24,    25,
      26,    80,    51,    52,    53,    54,    55,    56,    57
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      67,    68,     7,    30,    58,    38,    39,    15,    -2,     9,
      -5,    10,    63,    11,    12,    13,     3,    14,     9,    40,
      10,    69,    11,    12,    13,    27,    14,    64,    90,    91,
      92,    81,     4,    10,    15,    11,    12,    13,    32,    14,
      65,    43,    44,    15,    96,    45,    46,    47,    70,    70,
      48,    88,    89,    71,    79,    28,    15,    49,    70,    70,
      50,    33,    59,    83,    84,    76,    77,    78,    70,    34,
      95,    74,    75,    41,    60,    62,    66,    73,    72,    93,
      94,    82,    97,    61,    37,    31,    87,    86,    85
};

static const yytype_int8 yycheck[] =
{
      48,    49,     1,    22,    33,    20,    21,    26,     0,     1,
       9,     3,    41,     5,     6,     7,     0,     9,     1,    21,
       3,    50,     5,     6,     7,    22,     9,    42,    76,    77,
      78,    60,     8,     3,    26,     5,     6,     7,    24,     9,
      42,    22,    23,    26,    27,     9,    10,    11,    20,    20,
      14,    74,    75,    25,    25,     9,    26,    21,    20,    20,
      24,    24,     9,    25,    25,    15,    16,    17,    20,    24,
      22,    13,    14,    24,    18,     4,     9,    12,    19,    22,
      25,    61,    22,    36,    20,     9,    73,    72,    70
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    29,    30,     0,     8,    31,    34,     1,    32,     1,
       3,     5,     6,     7,     9,    26,    35,    36,    37,    39,
      41,    42,    43,    45,    46,    47,    48,    22,     9,    33,
      22,    37,    24,    24,    24,    40,    38,    35,    45,    45,
      46,    24,    44,    22,    23,     9,    10,    11,    14,    21,
      24,    50,    51,    52,    53,    54,    55,    56,    50,     9,
      18,    30,     4,    50,    45,    46,     9,    55,    55,    50,
      20,    25,    19,    12,    13,    14,    15,    16,    17,    25,
      49,    50,    34,    25,    25,    51,    52,    53,    54,    54,
      55,    55,    55,    22,    25,    22,    27,    22
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    28,    29,    30,    30,    32,    31,    31,    33,    33,
      34,    34,    34,    34,    35,    35,    36,    36,    36,    36,
      38,    37,    40,    39,    41,    42,    43,    44,    45,    45,
      45,    46,    46,    46,    47,    49,    48,    50,    50,    51,
      51,    52,    52,    53,    53,    53,    54,    54,    54,    54,
      55,    55,    55,    56,    56,    56,    56
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     2,     0,     0,     4,     3,     1,     3,
       2,     3,     3,     0,     1,     1,     1,     1,     1,     1,
       0,     5,     0,     5,     4,     3,     1,     3,     2,     3,
       1,     2,     2,     3,     5,     0,     6,     3,     1,     3,
       1,     3,     1,     3,     3,     1,     3,     3,     3,     1,
       2,     2,     1,     3,     1,     1,     1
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 5: /* $@1: %empty  */
#line 126 "parser.y"
         { current_type = (yyvsp[0].sval); }
#line 1253 "parser.tab.c"
    break;

  case 7: /* declaration: TYPE error SEMI  */
#line 127 "parser.y"
                      { yyerrok; }
#line 1259 "parser.tab.c"
    break;

  case 8: /* id_list: ID  */
#line 132 "parser.y"
                            { insert((yyvsp[0].sval)); }
#line 1265 "parser.tab.c"
    break;

  case 9: /* id_list: id_list COMMA ID  */
#line 133 "parser.y"
                            { insert((yyvsp[0].sval)); }
#line 1271 "parser.tab.c"
    break;

  case 11: /* statements: statements error SEMI  */
#line 140 "parser.y"
                            { yyerrok; }
#line 1277 "parser.tab.c"
    break;

  case 12: /* statements: statements error block_stmt  */
#line 141 "parser.y"
                                  { yyerrok; }
#line 1283 "parser.tab.c"
    break;

  case 20: /* $@2: %empty  */
#line 161 "parser.y"
           { open_scope(); }
#line 1289 "parser.tab.c"
    break;

  case 21: /* block_stmt: LBRACE $@2 declarations statements RBRACE  */
#line 161 "parser.y"
                                                            { close_scope(); }
#line 1295 "parser.tab.c"
    break;

  case 22: /* $@3: %empty  */
#line 166 "parser.y"
       { check_declared((yyvsp[0].sval)); assign_line = yylineno; assign_column = column_number - yyleng; }
#line 1301 "parser.tab.c"
    break;

  case 23: /* assign_stmt: ID $@3 ASSIGN expr SEMI  */
#line 167 "parser.y"
                     {
        if (get_type((yyvsp[-4].sval)) == 'i' && (yyvsp[-1].atributo).type == 'f') {
            semantic_errors++;
            fprintf(yyout, "Semantic Error on line %d, column %d: cannot assign float to int variable '%s'\n",
                assign_line, assign_column, (yyvsp[-4].sval));
        }
        char *value = widen((yyvsp[-1].atributo).addr, (yyvsp[-1].atributo).type, get_type((yyvsp[-4].sval)));
        gen("%s = %s", get_addr((yyvsp[-4].sval)), value);
    }
#line 1315 "parser.tab.c"
    break;

  case 24: /* if_cond: IF LPAREN expr RPAREN  */
#line 180 "parser.y"
                                { (yyval.ival) = new_label(); gen("ifFalse %s goto L%d", (yyvsp[-1].atributo).addr, (yyval.ival)); }
#line 1321 "parser.tab.c"
    break;

  case 25: /* if_else: if_cond matched_stmt ELSE  */
#line 185 "parser.y"
                                { (yyval.ival) = new_label(); gen("goto L%d", (yyval.ival)); gen("L%d:", (yyvsp[-2].ival)); }
#line 1327 "parser.tab.c"
    break;

  case 26: /* while_begin: WHILE  */
#line 190 "parser.y"
                                { (yyval.ival) = new_label(); gen("L%d:", (yyval.ival)); }
#line 1333 "parser.tab.c"
    break;

  case 27: /* while_cond: LPAREN expr RPAREN  */
#line 195 "parser.y"
                                { (yyval.ival) = new_label(); gen("ifFalse %s goto L%d", (yyvsp[-1].atributo).addr, (yyval.ival)); }
#line 1339 "parser.tab.c"
    break;

  case 28: /* matched_stmt: if_else matched_stmt  */
#line 200 "parser.y"
                                            { gen("L%d:", (yyvsp[-1].ival)); }
#line 1345 "parser.tab.c"
    break;

  case 29: /* matched_stmt: while_begin while_cond matched_stmt  */
#line 201 "parser.y"
                                            { gen("goto L%d", (yyvsp[-2].ival)); gen("L%d:", (yyvsp[-1].ival)); }
#line 1351 "parser.tab.c"
    break;

  case 31: /* open_stmt: if_cond statement  */
#line 207 "parser.y"
                                            { gen("L%d:", (yyvsp[-1].ival)); }
#line 1357 "parser.tab.c"
    break;

  case 32: /* open_stmt: if_else open_stmt  */
#line 208 "parser.y"
                                            { gen("L%d:", (yyvsp[-1].ival)); }
#line 1363 "parser.tab.c"
    break;

  case 33: /* open_stmt: while_begin while_cond open_stmt  */
#line 209 "parser.y"
                                            { gen("goto L%d", (yyvsp[-2].ival)); gen("L%d:", (yyvsp[-1].ival)); }
#line 1369 "parser.tab.c"
    break;

  case 34: /* print_stmt: PRINT LPAREN expr RPAREN SEMI  */
#line 215 "parser.y"
                                                         { gen("print %s", (yyvsp[-2].atributo).addr); }
#line 1375 "parser.tab.c"
    break;

  case 35: /* $@4: %empty  */
#line 220 "parser.y"
                   { check_declared((yyvsp[0].sval)); }
#line 1381 "parser.tab.c"
    break;

  case 36: /* read_stmt: READ LPAREN ID $@4 RPAREN SEMI  */
#line 220 "parser.y"
                                                         { gen("read %s", get_addr((yyvsp[-3].sval))); }
#line 1387 "parser.tab.c"
    break;

  case 37: /* expr: expr OR and_expr  */
#line 226 "parser.y"
                                    { (yyval.atributo).type = 'i'; (yyval.atributo).addr = new_temp(); gen("%s = %s || %s", (yyval.atributo).addr, (yyvsp[-2].atributo).addr, (yyvsp[0].atributo).addr); }
#line 1393 "parser.tab.c"
    break;

  case 39: /* and_expr: and_expr AND relop_expr  */
#line 232 "parser.y"
                                    { (yyval.atributo).type = 'i'; (yyval.atributo).addr = new_temp(); gen("%s = %s && %s", (yyval.atributo).addr, (yyvsp[-2].atributo).addr, (yyvsp[0].atributo).addr); }
#line 1399 "parser.tab.c"
    break;

  case 41: /* relop_expr: relop_expr RELOP add_expr  */
#line 238 "parser.y"
                                    { (yyval.atributo).type = 'i'; (yyval.atributo).addr = gen_binary((yyvsp[-1].sval), (yyvsp[-2].atributo).addr, (yyvsp[-2].atributo).type, (yyvsp[0].atributo).addr, (yyvsp[0].atributo).type); }
#line 1405 "parser.tab.c"
    break;

  case 43: /* add_expr: add_expr PLUS mult_expr  */
#line 244 "parser.y"
                                    { (yyval.atributo).type = arith_type((yyvsp[-2].atributo).type, (yyvsp[0].atributo).type); (yyval.atributo).addr = gen_binary("+", (yyvsp[-2].atributo).addr, (yyvsp[-2].atributo).type, (yyvsp[0].atributo).addr, (yyvsp[0].atributo).type); }
#line 1411 "parser.tab.c"
    break;

  case 44: /* add_expr: add_expr MINUS mult_expr  */
#line 245 "parser.y"
                                    { (yyval.atributo).type = arith_type((yyvsp[-2].atributo).type, (yyvsp[0].atributo).type); (yyval.atributo).addr = gen_binary("-", (yyvsp[-2].atributo).addr, (yyvsp[-2].atributo).type, (yyvsp[0].atributo).addr, (yyvsp[0].atributo).type); }
#line 1417 "parser.tab.c"
    break;

  case 46: /* mult_expr: mult_expr MULT unary_expr  */
#line 251 "parser.y"
                                    { (yyval.atributo).type = arith_type((yyvsp[-2].atributo).type, (yyvsp[0].atributo).type); (yyval.atributo).addr = gen_binary("*", (yyvsp[-2].atributo).addr, (yyvsp[-2].atributo).type, (yyvsp[0].atributo).addr, (yyvsp[0].atributo).type); }
#line 1423 "parser.tab.c"
    break;

  case 47: /* mult_expr: mult_expr DIV unary_expr  */
#line 252 "parser.y"
                                    { (yyval.atributo).type = arith_type((yyvsp[-2].atributo).type, (yyvsp[0].atributo).type); (yyval.atributo).addr = gen_binary("/", (yyvsp[-2].atributo).addr, (yyvsp[-2].atributo).type, (yyvsp[0].atributo).addr, (yyvsp[0].atributo).type); }
#line 1429 "parser.tab.c"
    break;

  case 48: /* mult_expr: mult_expr MOD unary_expr  */
#line 254 "parser.y"
                                    {
                                        if ((yyvsp[-2].atributo).type == 'f' || (yyvsp[0].atributo).type == 'f') {
                                            semantic_errors++;
                                            fprintf(yyout, "Semantic Error on line %d, column %d: operator '%%' requires int operands\n",
                                                yylineno, column_number - yyleng);
                                            (yyval.atributo).type = 'e';
                                            (yyval.atributo).addr = (yyvsp[-2].atributo).addr;
                                        } else {
                                            (yyval.atributo).type = arith_type((yyvsp[-2].atributo).type, (yyvsp[0].atributo).type);
                                            (yyval.atributo).addr = gen_binary("%", (yyvsp[-2].atributo).addr, (yyvsp[-2].atributo).type, (yyvsp[0].atributo).addr, (yyvsp[0].atributo).type);
                                        }
                                    }
#line 1446 "parser.tab.c"
    break;

  case 50: /* unary_expr: NOT unary_expr  */
#line 271 "parser.y"
                                    { (yyval.atributo).type = 'i'; (yyval.atributo).addr = new_temp(); gen("%s = not %s", (yyval.atributo).addr, (yyvsp[0].atributo).addr); }
#line 1452 "parser.tab.c"
    break;

  case 51: /* unary_expr: MINUS unary_expr  */
#line 272 "parser.y"
                                        { (yyval.atributo).type = (yyvsp[0].atributo).type; (yyval.atributo).addr = new_temp(); gen("%s = minus %s", (yyval.atributo).addr, (yyvsp[0].atributo).addr); }
#line 1458 "parser.tab.c"
    break;

  case 53: /* factor: LPAREN expr RPAREN  */
#line 278 "parser.y"
                                    { (yyval.atributo).type = (yyvsp[-1].atributo).type; (yyval.atributo).addr = (yyvsp[-1].atributo).addr; }
#line 1464 "parser.tab.c"
    break;

  case 54: /* factor: ID  */
#line 279 "parser.y"
                                    { check_declared((yyvsp[0].sval)); (yyval.atributo).type = get_type((yyvsp[0].sval)); (yyval.atributo).addr = get_addr((yyvsp[0].sval)); }
#line 1470 "parser.tab.c"
    break;

  case 55: /* factor: NUM_INT  */
#line 280 "parser.y"
                                    { (yyval.atributo).type = 'i'; (yyval.atributo).addr = (yyvsp[0].sval); }
#line 1476 "parser.tab.c"
    break;

  case 56: /* factor: NUM_FLOAT  */
#line 281 "parser.y"
                                    { (yyval.atributo).type = 'f'; (yyval.atributo).addr = (yyvsp[0].sval); }
#line 1482 "parser.tab.c"
    break;


#line 1486 "parser.tab.c"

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
      yyerror (YY_("syntax error"));
    }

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
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 285 "parser.y"

/*--------------------------- Funções Auxiliares ---------------------------*/

/* Reporta erro sintático com linha e coluna */
void yyerror(const char *s) {
    syntax_errors++;
    if (yytext[0] == '\0') {
        fprintf(yyout, "Syntax Error on line %d, column %d: %s (end of file)\n",
                yylineno, column_number, s);
    } else {
        fprintf(yyout, "Syntax Error on line %d, column %d: %s (near '%s')\n",
                yylineno, column_number - yyleng, s, yytext);
    }
}

/* Procura a variável do escopo mais interno para o global */
int search(char *name){
    for(int i = symbols - 1; i >= 0; i--){
        if(strcmp(table[i].name, name) == 0){
            return i;
        }
    }
    return -1;
}

/* Adiciona variável no escopo atual, com erro se ela já existir nele */
void insert(char *name){
    for(int i = symbols - 1; i >= 0 && table[i].scope == current_scope; i--){
        if(strcmp(table[i].name, name) == 0){
            semantic_errors++;
            fprintf(yyout, "Semantic Error on line %d, column %d: '%s' already declared in this scope\n",
                yylineno, column_number - yyleng, name);
            return;
        }
    }

    if(symbols == 1000 || strlen(name) >= 256){
        semantic_errors++;
        fprintf(yyout, "Symbol table limit on line %d, column %d: '%s'\n",
            yylineno, column_number - yyleng, name);
        return;
    }

    table[symbols].name = name;
    table[symbols].type = current_type;
    table[symbols].scope = current_scope;
    symbols++;
}

/* Entra em um novo escopo */
void open_scope(void){
    current_scope++;
}

/* Mostra e remove as variáveis do escopo, e volta para o de fora */
void close_scope(void){
    show_scope();
    while(symbols > 0 && table[symbols - 1].scope == current_scope){
        symbols--;
    }
    current_scope--;
}

/* Reporta erro se a variável não foi declarada */
void check_declared(char *name){
    if(search(name) == -1){
        semantic_errors++;
        fprintf(yyout, "Semantic Error on line %d, column %d: '%s' not declared\n",
            yylineno, column_number - yyleng, name);
    }
}

/* Tipo do resultado: float se um dos operandos for float */
char arith_type(char a, char b){
    if(a == 'e' || b == 'e'){
        return 'e'; 
    }  
    if(a == 'f' || b == 'f'){
        return 'f';  
    } 
    return 'i';
}

/* Retorna o tipo da variável */
char get_type(char *name){
    int i = search(name);
    if(i == -1){
        return 'e';
    } 
    return table[i].type[0];   
}

/* Exibe as variáveis do escopo atual */
void show_scope(void){
    if(symbols == 0 || table[symbols - 1].scope != current_scope){
        return;  
    } 
    fprintf(yyout, "\nSymbol table (scope %d)\n", current_scope);
    fprintf(yyout, "Name | Type | Scope\n");
    for(int i = 0; i < symbols; i++){
        if(table[i].scope == current_scope){
            fprintf(yyout, "%s | %s | %d\n", table[i].name, table[i].type, table[i].scope);
        }
    }
}

/* Cria um novo temporário */
char *new_temp(void){
    char name[20];
    sprintf(name, "t%d", temps++);
    return strdup(name);
}

/* Cria um novo rótulo */
int new_label(void){ 
    return labels++; 
}

/* x no escopo global, x.1 dentro de um bloco */
char *get_addr(char *name){
    char addr[300];
    int i = search(name);
    if(i == -1 || table[i].scope == 0){
        return name;
    } 
    sprintf(addr, "%s.%d", name, table[i].scope);
    return strdup(addr);
}

/* Converte int para float quando precisa */
char *widen(char *addr, char from, char to){
    if(from == 'i' && to == 'f'){
        char *temp = new_temp();
        gen("%s = (float) %s", temp, addr);
        return temp;
    }
    return addr;
}

/* Converte os operandos se precisar e gera a operação em um temporário */
char *gen_binary(char *op, char *a1, char t1, char *a2, char t2){
    char type = arith_type(t1, t2);
    a1 = widen(a1, t1, type);
    a2 = widen(a2, t2, type);
    char *temp = new_temp();
    gen("%s = %s %s %s", temp, a1, op, a2);
    return temp;
}

/* Exibe o código de três endereços */
void show_code(void){
    fprintf(yyout, "\nIntermediate code\n");
    for(int i = 0; i < code_lines; i++){
        fprintf(yyout, "%s\n", code[i]);
    }
}

int main(int argc, char *argv[]){
    yyin = fopen(argv[1], "r");
    yyout=stdout;

    /* Só mostra sucesso se não houve erro sintático */
    if (yyparse() == 0 && syntax_errors == 0) {
        fprintf(yyout, "Syntactic analysis completed successfully\n");
        if (semantic_errors == 0) {
            fprintf(yyout, "Semantic analysis completed successfully\n");
        }
    }

    /* Fecha os escopos que ficaram abertos por erro e mostra o global */
    while (current_scope > 0){
        close_scope(); 
    }  
    show_scope();

    /* Só mostra o código intermediário se não houve nenhum erro */
    if (lexical_errors == 0 && syntax_errors == 0 && semantic_errors == 0) {
        show_code();
    }                             
    fclose(yyin);
    return 0;
}

