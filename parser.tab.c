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
#line 2 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yylex();
extern int yylineno;
extern char* yytext;
void yyerror(const char *s);

/* ── Настройки Python ───────────────────────────────────────── */
int use_dataclass = 1;
int dataclass_imported = 0;

/* ── Структуры ───────────────────────────────────────────────── */
#define MAX_FIELDS 64
#define FIELD_NAME_LEN 64
#define FIELD_TYPE_LEN 32

typedef struct {
    char type[FIELD_TYPE_LEN];
    char name[FIELD_NAME_LEN];
} Field;

Field struct_fields[MAX_FIELDS];
int struct_field_count = 0;
int indent_level = 0;

void print_indent() {
    for (int i = 0; i < indent_level; i++)
        printf("    ");
}

const char* c_type_to_py(const char* t) {
    if (strcmp(t,"int")   == 0) return "int";
    if (strcmp(t,"float") == 0) return "float";
    if (strcmp(t,"char")  == 0) return "str";
    if (strcmp(t,"void")  == 0) return "None";
    return t;
}

void emit_dataclass(const char* name) {
    if (!dataclass_imported) {
        printf("from dataclasses import dataclass\n\n");
        dataclass_imported = 1;
    }
    printf("@dataclass\nclass %s:\n", name);
    if (struct_field_count == 0) {
        printf("    pass\n");
    } else {
        for (int i = 0; i < struct_field_count; i++) {
            printf("    %s: %s = 0\n",
                   struct_fields[i].name,
                   c_type_to_py(struct_fields[i].type));
        }
    }
    printf("\n");
}

void emit_class(const char* name) {
    printf("class %s:\n    def __init__(self", name);
    for (int i = 0; i < struct_field_count; i++)
        printf(", %s=0", struct_fields[i].name);
    printf("):\n");
    if (struct_field_count == 0)
        printf("        pass\n");
    else {
        for (int i = 0; i < struct_field_count; i++)
            printf("        self.%s = %s\n",
                   struct_fields[i].name,
                   struct_fields[i].name);
    }
    printf("\n");
}

void handle_print(char* fmt, char* args) {
    print_indent();
    int len = strlen(fmt);
    int has_newline = (len >= 4 && fmt[len-3]=='\\' && fmt[len-2]=='n');
    if (has_newline) {
        fmt[len-3] = '"';
        fmt[len-2] = '\0';
    }
    const char* end_arg = has_newline ? "" : ", end=\"\"";
    if (args == NULL)
        printf("print(%s%s)\n", fmt, end_arg);
    else
        printf("print(%s %% (%s)%s)\n", fmt, args, end_arg);
}

void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s. Last token: '%s'\n",
            yylineno, s, yytext);
    exit(1);
}

#line 168 "parser.tab.c"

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
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_NUM = 4,                        /* NUM  */
  YYSYMBOL_STRING_LITERAL = 5,             /* STRING_LITERAL  */
  YYSYMBOL_TYPE = 6,                       /* TYPE  */
  YYSYMBOL_STRUCT = 7,                     /* STRUCT  */
  YYSYMBOL_IF = 8,                         /* IF  */
  YYSYMBOL_ELSE = 9,                       /* ELSE  */
  YYSYMBOL_WHILE = 10,                     /* WHILE  */
  YYSYMBOL_RETURN = 11,                    /* RETURN  */
  YYSYMBOL_PRINT = 12,                     /* PRINT  */
  YYSYMBOL_SCANF = 13,                     /* SCANF  */
  YYSYMBOL_LPAREN = 14,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 15,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 16,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 17,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 18,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 19,                  /* RBRACKET  */
  YYSYMBOL_SEMICOLON = 20,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 21,                     /* COMMA  */
  YYSYMBOL_DOT = 22,                       /* DOT  */
  YYSYMBOL_ASSIGN = 23,                    /* ASSIGN  */
  YYSYMBOL_EQ = 24,                        /* EQ  */
  YYSYMBOL_NEQ = 25,                       /* NEQ  */
  YYSYMBOL_LT = 26,                        /* LT  */
  YYSYMBOL_GT = 27,                        /* GT  */
  YYSYMBOL_LE = 28,                        /* LE  */
  YYSYMBOL_GE = 29,                        /* GE  */
  YYSYMBOL_PLUS = 30,                      /* PLUS  */
  YYSYMBOL_MINUS = 31,                     /* MINUS  */
  YYSYMBOL_MUL = 32,                       /* MUL  */
  YYSYMBOL_DIV = 33,                       /* DIV  */
  YYSYMBOL_LOWER_THAN_ELSE = 34,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_YYACCEPT = 35,                  /* $accept  */
  YYSYMBOL_program = 36,                   /* program  */
  YYSYMBOL_decl_list = 37,                 /* decl_list  */
  YYSYMBOL_struct_def = 38,                /* struct_def  */
  YYSYMBOL_struct_field_list = 39,         /* struct_field_list  */
  YYSYMBOL_struct_field = 40,              /* struct_field  */
  YYSYMBOL_func_def = 41,                  /* func_def  */
  YYSYMBOL_42_1 = 42,                      /* $@1  */
  YYSYMBOL_args = 43,                      /* args  */
  YYSYMBOL_arg_list = 44,                  /* arg_list  */
  YYSYMBOL_if_head = 45,                   /* if_head  */
  YYSYMBOL_while_head = 46,                /* while_head  */
  YYSYMBOL_statement_list = 47,            /* statement_list  */
  YYSYMBOL_statement = 48,                 /* statement  */
  YYSYMBOL_49_2 = 49,                      /* $@2  */
  YYSYMBOL_call_args = 50,                 /* call_args  */
  YYSYMBOL_expression = 51                 /* expression  */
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
#define YYLAST   286

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  35
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  17
/* YYNRULES -- Number of rules.  */
#define YYNRULES  58
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  151

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   289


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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   116,   116,   126,   128,   129,   133,   143,   145,   149,
     157,   165,   177,   176,   189,   190,   194,   196,   205,   214,
     222,   224,   228,   231,   234,   237,   240,   243,   246,   249,
     252,   255,   258,   262,   261,   271,   274,   277,   281,   286,
     288,   297,   298,   299,   300,   301,   302,   303,   304,   305,
     306,   307,   308,   309,   310,   311,   313,   314,   315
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
  "\"end of file\"", "error", "\"invalid token\"", "ID", "NUM",
  "STRING_LITERAL", "TYPE", "STRUCT", "IF", "ELSE", "WHILE", "RETURN",
  "PRINT", "SCANF", "LPAREN", "RPAREN", "LBRACE", "RBRACE", "LBRACKET",
  "RBRACKET", "SEMICOLON", "COMMA", "DOT", "ASSIGN", "EQ", "NEQ", "LT",
  "GT", "LE", "GE", "PLUS", "MINUS", "MUL", "DIV", "LOWER_THAN_ELSE",
  "$accept", "program", "decl_list", "struct_def", "struct_field_list",
  "struct_field", "func_def", "$@1", "args", "arg_list", "if_head",
  "while_head", "statement_list", "statement", "$@2", "call_args",
  "expression", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-61)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -61,    22,    53,   -61,    52,    92,   -61,   -61,    30,    81,
      94,   -61,    96,    98,    95,     3,   -61,   -61,   108,   112,
     125,   109,   -61,   117,   135,    76,   137,   -61,   -61,   -61,
     141,   -61,   130,   124,   133,   -61,    20,   159,   161,   143,
     155,     1,   162,   175,   -61,   -61,   -61,   -61,   170,   241,
       1,   172,     1,    17,   188,     1,     1,   256,   -61,   -61,
       1,   154,   198,     1,   136,   148,   -61,   184,    -3,   236,
      57,   194,   168,   201,   -61,     1,   199,    -1,    42,   244,
       1,   215,    78,   -61,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,    18,    41,   222,   -61,   -61,   212,
       1,   227,     1,   -61,   214,   182,   -61,   235,   237,   -61,
      43,    93,   -61,   -61,   253,   253,    47,    47,    47,    47,
     -25,   -25,   -61,   -61,   232,     1,   234,   255,   -61,   236,
       1,   196,   252,   -61,   -61,   -61,   -61,   -61,   -61,    77,
     -61,   -61,   210,   -61,   -61,   257,   -61,   -61,   -61,   160,
     -61
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,     0,     0,     4,     5,     0,     0,
      14,     7,     0,     0,    15,     0,    16,    12,     0,     0,
       0,     0,     8,     0,     0,     0,     0,     6,    20,    17,
       0,     9,     0,     0,     0,    11,     0,     0,     0,     0,
       0,     0,     0,     0,    13,    20,    20,    21,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    42,    41,    43,
       0,     0,     0,     0,     0,     0,    10,     0,     0,    39,
       0,     0,     0,     0,    22,     0,     0,     0,     0,     0,
       0,     0,     0,    31,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    32,    35,    37,     0,
       0,     0,     0,    24,     0,     0,    25,     0,     0,    58,
       0,     0,    56,    54,    48,    49,    50,    52,    51,    53,
      44,    45,    46,    47,     0,     0,     0,     0,    36,    40,
       0,     0,     0,    23,    18,    19,    57,    55,    28,     0,
      30,    33,     0,    26,    38,     0,    20,    27,    29,     0,
      34
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -61,   -61,   -61,   -61,   -61,   -61,   -61,   -61,   -61,   -61,
     -61,   -61,   -45,   -61,   -61,   -60,   -39
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     6,    15,    22,     7,    23,    13,    14,
      45,    46,    33,    47,   146,    68,    69
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      64,    65,    61,    95,    57,    58,    59,    92,    93,    19,
      20,    70,    99,    72,   107,    60,    77,    78,   100,   110,
      21,    82,     3,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    93,   124,    49,    73,   105,    74,    50,   125,
      75,   111,    51,    52,    10,   114,   115,   116,   117,   118,
     119,   120,   121,   122,   123,     8,   126,   108,   136,     4,
       5,   129,   100,   131,   100,   139,    84,    85,    86,    87,
      88,    89,    90,    91,    92,    93,   101,    90,    91,    92,
      93,    84,    85,    86,    87,    88,    89,    90,    91,    92,
      93,   142,   145,   113,    30,     9,    31,    11,   100,    16,
      12,   149,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    93,   137,    17,    24,    25,    18,    84,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    36,    26,    27,
      37,    38,    39,    28,    40,    41,    42,    43,    29,    36,
      32,    44,    37,    38,    39,    34,    40,    41,    42,    43,
      35,    36,    48,    96,    37,    38,    39,    55,    40,    41,
      42,    43,    53,    36,    54,    97,    37,    38,    39,    56,
      40,    41,    42,    43,    83,    71,    62,   150,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    93,   103,    63,
      66,    76,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    93,   133,    94,    98,   104,    84,    85,    86,    87,
      88,    89,    90,    91,    92,    93,   143,   102,   112,   106,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
     147,   127,   128,   132,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    57,    58,    59,    57,    58,    59,
     130,   134,   138,   135,   140,    60,    67,     0,    60,   109,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      79,   141,   144,     0,    80,     0,     0,   148,    81,    86,
      87,    88,    89,    90,    91,    92,    93
};

static const yytype_int16 yycheck[] =
{
      45,    46,    41,    63,     3,     4,     5,    32,    33,     6,
       7,    50,    15,    52,    15,    14,    55,    56,    21,    79,
      17,    60,     0,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    15,    14,    18,    75,    20,    18,    21,
      23,    80,    22,    23,    14,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    93,     3,    15,    15,    15,     6,
       7,   100,    21,   102,    21,   125,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    19,    30,    31,    32,
      33,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,   130,    15,    15,    18,     3,    20,    16,    21,     3,
       6,   146,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    19,    15,     6,     3,    21,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,     3,     3,    20,
       6,     7,     8,    16,    10,    11,    12,    13,     3,     3,
       3,    17,     6,     7,     8,     4,    10,    11,    12,    13,
      20,     3,    19,    17,     6,     7,     8,    14,    10,    11,
      12,    13,     3,     3,     3,    17,     6,     7,     8,    14,
      10,    11,    12,    13,    20,     3,    14,    17,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    20,    14,
      20,     3,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    20,     5,    20,     4,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    20,    23,     3,    20,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      20,     9,    20,    19,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,     3,     4,     5,     3,     4,     5,
      23,    16,    20,    16,    20,    14,    15,    -1,    14,    15,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      14,    16,    20,    -1,    18,    -1,    -1,    20,    22,    26,
      27,    28,    29,    30,    31,    32,    33
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    36,    37,     0,     6,     7,    38,    41,     3,     3,
      14,    16,     6,    43,    44,    39,     3,    15,    21,     6,
       7,    17,    40,    42,     6,     3,     3,    20,    16,     3,
      18,    20,     3,    47,     4,    20,     3,     6,     7,     8,
      10,    11,    12,    13,    17,    45,    46,    48,    19,    14,
      18,    22,    23,     3,     3,    14,    14,     3,     4,     5,
      14,    51,    14,    14,    47,    47,    20,    15,    50,    51,
      51,     3,    51,    18,    20,    23,     3,    51,    51,    14,
      18,    22,    51,    20,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,     5,    50,    17,    17,    20,    15,
      21,    19,    23,    20,     4,    51,    20,    15,    15,    15,
      50,    51,     3,    15,    51,    51,    51,    51,    51,    51,
      51,    51,    51,    51,    15,    21,    15,     9,    20,    51,
      23,    51,    19,    20,    16,    16,    15,    19,    20,    50,
      20,    16,    51,    20,    20,    15,    49,    20,    20,    47,
      17
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    35,    36,    37,    37,    37,    38,    39,    39,    40,
      40,    40,    42,    41,    43,    43,    44,    44,    45,    46,
      47,    47,    48,    48,    48,    48,    48,    48,    48,    48,
      48,    48,    48,    49,    48,    48,    48,    48,    48,    50,
      50,    51,    51,    51,    51,    51,    51,    51,    51,    51,
      51,    51,    51,    51,    51,    51,    51,    51,    51
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     2,     6,     0,     2,     3,
       6,     4,     0,     9,     0,     1,     2,     4,     5,     5,
       0,     2,     3,     5,     4,     4,     6,     7,     5,     7,
       5,     3,     3,     0,     8,     3,     5,     4,     6,     1,
       3,     1,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     4,     3,     4,     3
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
  case 2: /* program: decl_list  */
#line 117 "parser.y"
    {
        printf("def read_int():\n");
        printf("    try:\n");
        printf("        return int(input())\n");
        printf("    except:\n");
        printf("        return -1\n\n");
        printf("\nif __name__ == \"__main__\":\n    main()\n");
    }
#line 1327 "parser.tab.c"
    break;

  case 6: /* struct_def: STRUCT ID LBRACE struct_field_list RBRACE SEMICOLON  */
#line 134 "parser.y"
    {
        if (use_dataclass)
            emit_dataclass((yyvsp[-4].sval));
        else
            emit_class((yyvsp[-4].sval));
        struct_field_count = 0;
    }
#line 1339 "parser.tab.c"
    break;

  case 9: /* struct_field: TYPE ID SEMICOLON  */
#line 150 "parser.y"
    {
        if (struct_field_count < MAX_FIELDS) {
            strncpy(struct_fields[struct_field_count].type, (yyvsp[-2].sval), FIELD_TYPE_LEN-1);
            strncpy(struct_fields[struct_field_count].name, (yyvsp[-1].sval), FIELD_NAME_LEN-1);
            struct_field_count++;
        }
    }
#line 1351 "parser.tab.c"
    break;

  case 10: /* struct_field: TYPE ID LBRACKET NUM RBRACKET SEMICOLON  */
#line 158 "parser.y"
    {
        if (struct_field_count < MAX_FIELDS) {
            strncpy(struct_fields[struct_field_count].type, (yyvsp[-5].sval), FIELD_TYPE_LEN-1);
            strncpy(struct_fields[struct_field_count].name, (yyvsp[-4].sval), FIELD_NAME_LEN-1);
            struct_field_count++;
        }
    }
#line 1363 "parser.tab.c"
    break;

  case 11: /* struct_field: STRUCT ID ID SEMICOLON  */
#line 166 "parser.y"
    {
        if (struct_field_count < MAX_FIELDS) {
            strncpy(struct_fields[struct_field_count].type, (yyvsp[-2].sval), FIELD_TYPE_LEN-1);
            strncpy(struct_fields[struct_field_count].name, (yyvsp[-1].sval), FIELD_NAME_LEN-1);
            struct_field_count++;
        }
    }
#line 1375 "parser.tab.c"
    break;

  case 12: /* $@1: %empty  */
#line 177 "parser.y"
    {
        printf("def %s(%s):\n", (yyvsp[-3].sval), (yyvsp[-1].sval) ? (yyvsp[-1].sval) : "");
        indent_level = 1;
    }
#line 1384 "parser.tab.c"
    break;

  case 13: /* func_def: TYPE ID LPAREN args RPAREN $@1 LBRACE statement_list RBRACE  */
#line 182 "parser.y"
    {
        indent_level = 0;
        printf("\n");
    }
#line 1393 "parser.tab.c"
    break;

  case 14: /* args: %empty  */
#line 189 "parser.y"
                       { (yyval.sval) = NULL; }
#line 1399 "parser.tab.c"
    break;

  case 15: /* args: arg_list  */
#line 190 "parser.y"
                  { (yyval.sval) = (yyvsp[0].sval);   }
#line 1405 "parser.tab.c"
    break;

  case 16: /* arg_list: TYPE ID  */
#line 195 "parser.y"
      { (yyval.sval) = (yyvsp[0].sval); }
#line 1411 "parser.tab.c"
    break;

  case 17: /* arg_list: arg_list COMMA TYPE ID  */
#line 197 "parser.y"
    {
        char buf[1024];
        snprintf(buf, sizeof(buf), "%s, %s", (yyvsp[-3].sval), (yyvsp[0].sval));
        (yyval.sval) = strdup(buf);
    }
#line 1421 "parser.tab.c"
    break;

  case 18: /* if_head: IF LPAREN expression RPAREN LBRACE  */
#line 206 "parser.y"
    {
        print_indent();
        printf("if %s:\n", (yyvsp[-2].sval));
        indent_level++;
    }
#line 1431 "parser.tab.c"
    break;

  case 19: /* while_head: WHILE LPAREN expression RPAREN LBRACE  */
#line 215 "parser.y"
    {
        print_indent();
        printf("while %s:\n", (yyvsp[-2].sval));
        indent_level++;
    }
#line 1441 "parser.tab.c"
    break;

  case 22: /* statement: TYPE ID SEMICOLON  */
#line 229 "parser.y"
      { print_indent(); printf("%s = 0\n", (yyvsp[-1].sval)); }
#line 1447 "parser.tab.c"
    break;

  case 23: /* statement: TYPE ID ASSIGN expression SEMICOLON  */
#line 232 "parser.y"
      { print_indent(); printf("%s = %s\n", (yyvsp[-3].sval), (yyvsp[-1].sval)); }
#line 1453 "parser.tab.c"
    break;

  case 24: /* statement: ID ASSIGN expression SEMICOLON  */
#line 235 "parser.y"
      { print_indent(); printf("%s = %s\n", (yyvsp[-3].sval), (yyvsp[-1].sval)); }
#line 1459 "parser.tab.c"
    break;

  case 25: /* statement: STRUCT ID ID SEMICOLON  */
#line 238 "parser.y"
      { print_indent(); printf("%s = %s()\n", (yyvsp[-1].sval), (yyvsp[-2].sval)); }
#line 1465 "parser.tab.c"
    break;

  case 26: /* statement: ID DOT ID ASSIGN expression SEMICOLON  */
#line 241 "parser.y"
      { print_indent(); printf("%s.%s = %s\n", (yyvsp[-5].sval), (yyvsp[-3].sval), (yyvsp[-1].sval)); }
#line 1471 "parser.tab.c"
    break;

  case 27: /* statement: ID LBRACKET expression RBRACKET ASSIGN expression SEMICOLON  */
#line 244 "parser.y"
      { print_indent(); printf("%s[%s] = %s\n", (yyvsp[-6].sval), (yyvsp[-4].sval), (yyvsp[-1].sval)); }
#line 1477 "parser.tab.c"
    break;

  case 28: /* statement: PRINT LPAREN STRING_LITERAL RPAREN SEMICOLON  */
#line 247 "parser.y"
      { handle_print((yyvsp[-2].sval), NULL); }
#line 1483 "parser.tab.c"
    break;

  case 29: /* statement: PRINT LPAREN STRING_LITERAL COMMA call_args RPAREN SEMICOLON  */
#line 250 "parser.y"
      { handle_print((yyvsp[-4].sval), (yyvsp[-2].sval)); }
#line 1489 "parser.tab.c"
    break;

  case 30: /* statement: SCANF LPAREN call_args RPAREN SEMICOLON  */
#line 253 "parser.y"
      { /* пропускаем scanf */ }
#line 1495 "parser.tab.c"
    break;

  case 31: /* statement: RETURN expression SEMICOLON  */
#line 256 "parser.y"
      { print_indent(); printf("return %s\n", (yyvsp[-1].sval)); }
#line 1501 "parser.tab.c"
    break;

  case 32: /* statement: if_head statement_list RBRACE  */
#line 259 "parser.y"
      { indent_level--; }
#line 1507 "parser.tab.c"
    break;

  case 33: /* $@2: %empty  */
#line 262 "parser.y"
      {
          indent_level--;
          print_indent();
          printf("else:\n");
          indent_level++;
      }
#line 1518 "parser.tab.c"
    break;

  case 34: /* statement: if_head statement_list RBRACE ELSE LBRACE $@2 statement_list RBRACE  */
#line 269 "parser.y"
      { indent_level--; }
#line 1524 "parser.tab.c"
    break;

  case 35: /* statement: while_head statement_list RBRACE  */
#line 272 "parser.y"
      { indent_level--; }
#line 1530 "parser.tab.c"
    break;

  case 36: /* statement: ID LPAREN call_args RPAREN SEMICOLON  */
#line 275 "parser.y"
      { print_indent(); printf("%s(%s)\n", (yyvsp[-4].sval), (yyvsp[-2].sval)); }
#line 1536 "parser.tab.c"
    break;

  case 37: /* statement: ID LPAREN RPAREN SEMICOLON  */
#line 278 "parser.y"
      { print_indent(); printf("%s()\n", (yyvsp[-3].sval)); }
#line 1542 "parser.tab.c"
    break;

  case 38: /* statement: TYPE ID LBRACKET NUM RBRACKET SEMICOLON  */
#line 282 "parser.y"
      { print_indent(); printf("%s = [0] * %s\n", (yyvsp[-4].sval), (yyvsp[-2].sval)); }
#line 1548 "parser.tab.c"
    break;

  case 39: /* call_args: expression  */
#line 287 "parser.y"
      { (yyval.sval) = (yyvsp[0].sval); }
#line 1554 "parser.tab.c"
    break;

  case 40: /* call_args: call_args COMMA expression  */
#line 289 "parser.y"
    {
        char buf[1024];
        snprintf(buf, sizeof(buf), "%s, %s", (yyvsp[-2].sval), (yyvsp[0].sval));
        (yyval.sval) = strdup(buf);
    }
#line 1564 "parser.tab.c"
    break;

  case 41: /* expression: NUM  */
#line 297 "parser.y"
            { (yyval.sval) = (yyvsp[0].sval); }
#line 1570 "parser.tab.c"
    break;

  case 42: /* expression: ID  */
#line 298 "parser.y"
            { (yyval.sval) = (yyvsp[0].sval); }
#line 1576 "parser.tab.c"
    break;

  case 43: /* expression: STRING_LITERAL  */
#line 299 "parser.y"
                     { (yyval.sval) = (yyvsp[0].sval); }
#line 1582 "parser.tab.c"
    break;

  case 44: /* expression: expression PLUS expression  */
#line 300 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s + %s",      (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1588 "parser.tab.c"
    break;

  case 45: /* expression: expression MINUS expression  */
#line 301 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s - %s",      (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1594 "parser.tab.c"
    break;

  case 46: /* expression: expression MUL expression  */
#line 302 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s * %s",      (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1600 "parser.tab.c"
    break;

  case 47: /* expression: expression DIV expression  */
#line 303 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"int(%s / %s)", (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1606 "parser.tab.c"
    break;

  case 48: /* expression: expression EQ expression  */
#line 304 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s == %s",     (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1612 "parser.tab.c"
    break;

  case 49: /* expression: expression NEQ expression  */
#line 305 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s != %s",     (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1618 "parser.tab.c"
    break;

  case 50: /* expression: expression LT expression  */
#line 306 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s < %s",      (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1624 "parser.tab.c"
    break;

  case 51: /* expression: expression LE expression  */
#line 307 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s <= %s",     (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1630 "parser.tab.c"
    break;

  case 52: /* expression: expression GT expression  */
#line 308 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s > %s",      (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1636 "parser.tab.c"
    break;

  case 53: /* expression: expression GE expression  */
#line 309 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s >= %s",     (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1642 "parser.tab.c"
    break;

  case 54: /* expression: LPAREN expression RPAREN  */
#line 310 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"(%s)",         (yyvsp[-1].sval));    (yyval.sval)=strdup(b); }
#line 1648 "parser.tab.c"
    break;

  case 55: /* expression: ID LBRACKET expression RBRACKET  */
#line 312 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s[%s]",       (yyvsp[-3].sval),(yyvsp[-1].sval)); (yyval.sval)=strdup(b); }
#line 1654 "parser.tab.c"
    break;

  case 56: /* expression: ID DOT ID  */
#line 313 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s.%s",        (yyvsp[-2].sval),(yyvsp[0].sval)); (yyval.sval)=strdup(b); }
#line 1660 "parser.tab.c"
    break;

  case 57: /* expression: ID LPAREN call_args RPAREN  */
#line 314 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s(%s)",       (yyvsp[-3].sval),(yyvsp[-1].sval)); (yyval.sval)=strdup(b); }
#line 1666 "parser.tab.c"
    break;

  case 58: /* expression: ID LPAREN RPAREN  */
#line 315 "parser.y"
                                   { char b[512]; snprintf(b,sizeof(b),"%s()",         (yyvsp[-2].sval));    (yyval.sval)=strdup(b); }
#line 1672 "parser.tab.c"
    break;


#line 1676 "parser.tab.c"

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

#line 318 "parser.y"

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--class") == 0)
            use_dataclass = 0;

    yyparse();
    return 0;
}
