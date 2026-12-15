/* original parser id follows */
/* yysccsid[] = "@(#)yaccpar	1.9 (Berkeley) 02/21/93" */
/* (use YYMAJOR/YYMINOR for ifdefs dependent on parser version) */

#define YYBYACC 1
#define YYMAJOR 2
#define YYMINOR 0
#define YYPATCH 20221106

#define YYEMPTY        (-1)
#define yyclearin      (yychar = YYEMPTY)
#define yyerrok        (yyerrflag = 0)
#define YYRECOVERING() (yyerrflag != 0)
#define YYENOMEM       (-2)
#define YYEOF          0
#undef YYBTYACC
#define YYBTYACC 0
#define YYDEBUGSTR YYPREFIX "debug"
#define YYPREFIX "yy"

#define YYPURE 0

#line 2 "../../upstream/adv_cmds/localedef/parser.y"
/*-
 * Copyright 2010 Nexenta Systems, Inc.  All rights reserved.
 * Copyright 2015 John Marino <draco@marino.st>
 *
 * This source code is derived from the illumos localedef command, and
 * provided under BSD-style license terms by Nexenta Systems, Inc.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * POSIX localedef grammar.
 */

#include <wchar.h>
#include <stdio.h>
#include <limits.h>
#include "localedef.h"

#ifdef YYSTYPE
#undef  YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
#endif
#ifndef YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
#line 42 "../../upstream/adv_cmds/localedef/parser.y"
typedef union YYSTYPE {
	int		num;
	wchar_t		wc;
	char		*token;
	collsym_t	*collsym;
	collelem_t	*collelem;
} YYSTYPE;
#endif /* !YYSTYPE_IS_DECLARED */
#line 79 "parser.c"

/* compatibility with bison */
#ifdef YYPARSE_PARAM
/* compatibility with FreeBSD */
# ifdef YYPARSE_PARAM_TYPE
#  define YYPARSE_DECL() yyparse(YYPARSE_PARAM_TYPE YYPARSE_PARAM)
# else
#  define YYPARSE_DECL() yyparse(void *YYPARSE_PARAM)
# endif
#else
# define YYPARSE_DECL() yyparse(void)
#endif

/* Parameters sent to lex. */
#ifdef YYLEX_PARAM
# define YYLEX_DECL() yylex(void *YYLEX_PARAM)
# define YYLEX yylex(YYLEX_PARAM)
#else
# define YYLEX_DECL() yylex(void)
# define YYLEX yylex()
#endif

#if !(defined(yylex) || defined(YYSTATE))
int YYLEX_DECL();
#endif

/* Parameters sent to yyerror. */
#ifndef YYERROR_DECL
#define YYERROR_DECL() yyerror(const char *s)
#endif
#ifndef YYERROR_CALL
#define YYERROR_CALL(msg) yyerror(msg)
#endif

extern int YYPARSE_DECL();

#define T_CODE_SET 257
#define T_MB_CUR_MAX 258
#define T_MB_CUR_MIN 259
#define T_COM_CHAR 260
#define T_ESC_CHAR 261
#define T_LT 262
#define T_GT 263
#define T_NL 264
#define T_SEMI 265
#define T_COMMA 266
#define T_ELLIPSIS 267
#define T_RPAREN 268
#define T_LPAREN 269
#define T_QUOTE 270
#define T_NULL 271
#define T_WS 272
#define T_END 273
#define T_COPY 274
#define T_CHARMAP 275
#define T_WIDTH 276
#define T_CTYPE 277
#define T_ISUPPER 278
#define T_ISLOWER 279
#define T_ISALPHA 280
#define T_ISDIGIT 281
#define T_ISPUNCT 282
#define T_ISXDIGIT 283
#define T_ISSPACE 284
#define T_ISPRINT 285
#define T_ISGRAPH 286
#define T_ISBLANK 287
#define T_ISCNTRL 288
#define T_ISALNUM 289
#define T_ISSPECIAL 290
#define T_ISPHONOGRAM 291
#define T_ISIDEOGRAM 292
#define T_ISENGLISH 293
#define T_ISNUMBER 294
#define T_TOUPPER 295
#define T_TOLOWER 296
#define T_COLLATE 297
#define T_COLLATING_SYMBOL 298
#define T_COLLATING_ELEMENT 299
#define T_ORDER_START 300
#define T_ORDER_END 301
#define T_FORWARD 302
#define T_BACKWARD 303
#define T_POSITION 304
#define T_FROM 305
#define T_UNDEFINED 306
#define T_IGNORE 307
#define T_MESSAGES 308
#define T_YESSTR 309
#define T_NOSTR 310
#define T_YESEXPR 311
#define T_NOEXPR 312
#define T_MONETARY 313
#define T_INT_CURR_SYMBOL 314
#define T_CURRENCY_SYMBOL 315
#define T_MON_DECIMAL_POINT 316
#define T_MON_THOUSANDS_SEP 317
#define T_POSITIVE_SIGN 318
#define T_NEGATIVE_SIGN 319
#define T_MON_GROUPING 320
#define T_INT_FRAC_DIGITS 321
#define T_FRAC_DIGITS 322
#define T_P_CS_PRECEDES 323
#define T_P_SEP_BY_SPACE 324
#define T_N_CS_PRECEDES 325
#define T_N_SEP_BY_SPACE 326
#define T_P_SIGN_POSN 327
#define T_N_SIGN_POSN 328
#define T_INT_P_CS_PRECEDES 329
#define T_INT_N_CS_PRECEDES 330
#define T_INT_P_SEP_BY_SPACE 331
#define T_INT_N_SEP_BY_SPACE 332
#define T_INT_P_SIGN_POSN 333
#define T_INT_N_SIGN_POSN 334
#define T_NUMERIC 335
#define T_DECIMAL_POINT 336
#define T_THOUSANDS_SEP 337
#define T_GROUPING 338
#define T_TIME 339
#define T_ABDAY 340
#define T_DAY 341
#define T_ABMON 342
#define T_MON 343
#define T_ERA 344
#define T_ERA_D_FMT 345
#define T_ERA_T_FMT 346
#define T_ERA_D_T_FMT 347
#define T_ALT_DIGITS 348
#define T_D_T_FMT 349
#define T_D_FMT 350
#define T_T_FMT 351
#define T_AM_PM 352
#define T_T_FMT_AMPM 353
#define T_DATE_FMT 354
#define T_CHAR 355
#define T_NAME 356
#define T_NUMBER 357
#define T_SYMBOL 358
#define T_COLLSYM 359
#define T_COLLELEM 360
#define YYERRCODE 256
typedef int YYINT;
static const YYINT yylhs[] = {                           -1,
    0,    0,    3,    3,    4,    4,    1,    1,    5,    5,
    5,    5,    5,    5,    6,    6,    6,    2,    2,    7,
    7,    7,    7,    7,    7,    7,    8,    8,   15,   15,
   17,   17,   17,   16,   16,   18,   18,   18,   18,   18,
   18,   18,   11,   11,   19,   19,   20,   20,   20,   20,
   20,   20,   20,   20,   20,   20,   20,   20,   20,   20,
   20,   20,   20,   20,   20,   21,   21,   21,   23,   24,
   24,   22,   22,   25,   25,   25,   25,   12,   12,   12,
   26,   26,   28,   28,   28,   28,   29,   30,   27,   27,
   32,   32,   33,   33,   34,   34,   34,   31,   31,   35,
   35,   35,   36,   36,   36,   36,   36,   37,   37,   37,
   38,   38,   38,   38,   38,   38,   38,   39,   39,   40,
   40,   40,   40,    9,    9,    9,   41,   41,   43,   43,
   43,   43,   42,   10,   10,   10,   44,   44,   46,   46,
   46,   46,   46,   46,   47,   47,   47,   47,   47,   47,
   47,   47,   47,   47,   47,   47,   47,   47,   45,   45,
   45,   45,   48,   48,   13,   13,   13,   49,   49,   50,
   50,   51,   51,   52,   52,   14,   14,   14,   53,   53,
   54,   54,   56,   56,   56,   56,   56,   56,   56,   55,
   55,   55,   55,   55,   55,   55,   55,   57,   57,
};
static const YYINT yylen[] = {                            2,
    2,    1,    3,    2,    2,    1,    2,    1,    3,    3,
    3,    3,    3,    3,    3,    3,    3,    2,    1,    1,
    1,    1,    1,    1,    1,    1,    6,    6,    2,    1,
    2,    4,    1,    2,    1,    3,    3,    5,    5,    5,
    5,    1,    6,    6,    2,    1,    3,    3,    3,    3,
    3,    3,    3,    3,    3,    3,    3,    3,    3,    3,
    3,    3,    3,    3,    3,    3,    3,    1,    3,    1,
    1,    3,    1,    5,    5,    5,    5,    6,    6,    7,
    1,    2,    2,    2,    1,    1,    3,    5,    5,    6,
    3,    1,    3,    1,    1,    1,    1,    2,    1,    2,
    2,    3,    1,    1,    1,    1,    1,    3,    2,    1,
    1,    1,    1,    1,    1,    1,    3,    2,    1,    1,
    1,    1,    1,    6,    6,    7,    2,    1,    1,    1,
    1,    1,    3,    6,    6,    7,    2,    1,    1,    1,
    1,    1,    1,    1,    1,    1,    1,    1,    1,    1,
    1,    1,    1,    1,    1,    1,    1,    1,    3,    3,
    3,    4,    1,    3,    6,    6,    7,    2,    1,    3,
    3,    1,    1,    1,    3,    6,    6,    7,    2,    1,
    3,    3,    1,    1,    1,    1,    1,    1,    1,    1,
    1,    1,    1,    1,    1,    1,    1,    3,    1,
};
static const YYINT yydefred[] = {                         0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    8,   19,   20,   21,
   22,   23,   24,   25,   26,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    7,   18,    4,    6,    0,   14,   13,   11,   12,
    9,   10,   33,    0,    0,   30,   42,    0,    0,    0,
   35,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,   46,    0,    0,    0,    0,    0,   81,
    0,   85,   86,  129,  130,  131,  132,    0,    0,  128,
    0,  139,  140,  141,  142,  143,  144,    0,  145,  146,
  147,  148,  149,  150,  151,  152,  153,  154,  155,  156,
  157,  158,    0,    0,  138,    0,    0,  172,  173,    0,
    0,    0,  169,    0,  183,  184,  185,  186,  187,  192,
  191,  190,  188,  193,  194,  195,  189,  196,  197,    0,
    0,  180,    0,    0,    3,    5,    0,   31,    0,   29,
    0,    0,    0,    0,    0,   34,    0,    0,    0,   70,
   71,    0,   68,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,   73,    0,    0,    0,   45,    0,    0,    0,   95,
   96,   97,    0,    0,   94,    0,    0,    0,   82,   83,
   84,    0,    0,    0,  127,    0,    0,  163,    0,    0,
    0,    0,  137,    0,    0,  174,    0,    0,    0,    0,
  168,    0,    0,    0,    0,  179,    0,  199,    0,    0,
    0,    0,    0,   36,    0,    0,   37,    0,   17,   15,
   16,   47,    0,   48,   49,   50,   51,   52,   53,   54,
   55,   56,   57,   58,   59,   63,   62,   60,   61,    0,
    0,   64,    0,   65,    0,    0,   87,    0,  104,  106,
  103,  107,    0,  105,    0,   99,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,  133,    0,  161,    0,
    0,    0,    0,  159,  160,  171,    0,    0,    0,    0,
  170,    0,    0,    0,  181,  182,    0,   32,   27,    0,
    0,    0,    0,   28,    0,   66,   67,    0,    0,   72,
   44,   43,    0,  100,    0,   98,  101,  114,    0,  115,
  113,  116,  112,  111,    0,  110,    0,    0,   93,   79,
    0,   78,  125,    0,  124,  162,  164,  135,    0,  134,
  175,  166,    0,  165,  177,    0,  176,  198,   38,   40,
   41,   39,    0,    0,    0,    0,    0,   88,   89,  120,
  123,  121,  122,    0,  119,  102,    0,    0,   80,  126,
  136,  167,  178,   69,   74,   77,   75,   76,  117,  118,
  108,   90,
};
#if defined(YYDESTRUCT_CALL) || defined(YYSTYPE_TOSTRING)
static const YYINT yystos[] = {                           0,
  257,  258,  259,  260,  261,  275,  276,  277,  297,  308,
  313,  335,  339,  362,  363,  364,  367,  369,  370,  371,
  372,  373,  374,  375,  376,  270,  356,  365,  357,  357,
  355,  355,  264,  264,  264,  264,  264,  264,  264,  264,
  364,  367,  369,  270,  355,  366,  264,  264,  264,  264,
  264,  264,  264,  358,  377,  379,  264,  355,  358,  378,
  380,  274,  278,  279,  280,  281,  282,  283,  284,  285,
  286,  287,  288,  289,  290,  291,  292,  293,  294,  295,
  296,  368,  381,  382,  298,  299,  300,  368,  388,  389,
  390,  391,  392,  309,  310,  311,  312,  368,  403,  404,
  405,  314,  315,  316,  317,  318,  319,  320,  321,  322,
  323,  324,  325,  326,  327,  328,  329,  330,  331,  332,
  333,  334,  368,  406,  407,  408,  409,  336,  337,  338,
  368,  411,  412,  413,  340,  341,  342,  343,  344,  345,
  346,  347,  348,  349,  350,  351,  352,  353,  354,  368,
  415,  416,  417,  418,  270,  355,  267,  355,  273,  379,
  267,  357,  267,  357,  273,  380,  355,  356,  365,  355,
  358,  383,  386,  383,  383,  383,  383,  383,  383,  383,
  383,  383,  383,  383,  383,  383,  383,  383,  383,  269,
  384,  387,  384,  273,  273,  382,  358,  358,  264,  302,
  303,  304,  394,  395,  396,  273,  388,  273,  389,  391,
  392,  273,  403,  273,  404,  365,  270,  357,  410,  273,
  406,  273,  407,  365,  357,  357,  414,  273,  411,  273,
  412,  365,  273,  415,  273,  416,  365,  365,  419,  358,
  275,  355,  358,  264,  355,  358,  264,  276,  264,  264,
  264,  264,  265,  264,  264,  264,  264,  264,  264,  264,
  264,  264,  264,  264,  264,  264,  264,  264,  264,  355,
  358,  264,  265,  264,  277,  277,  264,  305,  267,  306,
  355,  358,  359,  360,  393,  397,  398,  264,  265,  266,
  297,  273,  297,  308,  273,  308,  264,  270,  264,  265,
  313,  273,  313,  264,  264,  264,  265,  335,  273,  335,
  264,  335,  273,  339,  264,  264,  265,  355,  264,  357,
  357,  357,  357,  264,  267,  385,  386,  266,  266,  387,
  264,  264,  365,  264,  301,  397,  264,  267,  270,  307,
  355,  358,  359,  360,  399,  400,  393,  395,  396,  264,
  297,  264,  264,  308,  264,  264,  357,  264,  313,  264,
  357,  264,  335,  264,  264,  335,  264,  365,  264,  264,
  264,  264,  265,  355,  358,  355,  358,  264,  264,  355,
  358,  359,  360,  401,  402,  264,  265,  301,  264,  264,
  264,  264,  264,  355,  268,  268,  268,  268,  270,  402,
  400,  264,
};
#endif /* YYDESTRUCT_CALL || YYSTYPE_TOSTRING */
static const YYINT yydgoto[] = {                         14,
   15,   16,   28,   46,   17,   82,   18,   19,   20,   21,
   22,   23,   24,   25,   55,   60,   56,   61,   83,   84,
  172,  191,  326,  173,  192,   89,   90,   91,   92,   93,
  285,  203,  204,  205,  286,  287,  345,  346,  384,  385,
   99,  100,  101,  124,  125,  126,  127,  219,  132,  133,
  134,  227,  151,  152,  153,  154,  239,
};
static const YYINT yysindex[] = {                      -113,
 -252, -324, -322, -326, -315, -210, -205, -157, -142, -124,
 -104,  -97,  -90,    0, -113,    1,    0,    0,    0,    0,
    0,    0,    0,    0,    0, -242,  -76,  -74,  -39,  -37,
   11,   35, -247, -249,  216, -237, -118,  131, -179,  -57,
    1,    0,    0,    0,    0, -239,    0,    0,    0,    0,
    0,    0,    0, -258, -248,    0,    0, -263, -245, -250,
    0, -228, -334, -334, -334, -334, -334, -334, -334, -334,
 -334, -334, -334, -334, -334, -334, -334, -334, -334, -103,
 -103, -121,  193,    0,  -45,  -30, -131, -253,   56,    0,
 -231,    0,    0,    0,    0,    0,    0, -254, -230,    0,
   42,    0,    0,    0,    0,    0,    0, -236,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,   27,   48,    0,   42,  -27,    0,    0,  -26,
 -261, -187,    0,   42,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0, -139,
 -112,    0,   42,   42,    0,    0,  -25,    0,   57,    0,
 -328,   70, -307,   71,   61,    0,   74,   75,  136,    0,
    0, -191,    0,  -68,  -66,  -46,  -44,  -41,  -21,  -19,
  -17,  -15,  -13,  -11,    7,    9,   15,   17,   37, -306,
   39,    0,   41,  124,  125,    0,  139,   99, -223,    0,
    0,    0,   43,  140,    0,  111,  134,  112,    0,    0,
    0,  102, -134,  103,    0,  148,  144,    0,   46,  100,
  110,  104,    0,  151,  152,    0,   51,   83, -183,   84,
    0,  156,   86,  -84,  128,    0,  158,    0,   53,   68,
  204,  113,  135,    0,  157,  159,    0,  205,    0,    0,
    0,    0, -262,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,  225,
  227,    0, -103,    0,  249,  251,    0,   42,    0,    0,
    0,    0,  253,    0, -241,    0, -257, -223, -117, -117,
  254,  222,  256,  257,  214,  259,    0,  260,    0,  168,
  262,  215,  263,    0,    0,    0,  172,  266,  196,  268,
    0,  269,  199,  271,    0,    0,   42,    0,    0,  272,
  273,  274,  275,    0,  276,    0,    0, -271, -270,    0,
    0,    0,  278,    0,  279,    0,    0,    0, -190,    0,
    0,    0,    0,    0,   55,    0, -235,  140,    0,    0,
  280,    0,    0,  281,    0,    0,    0,    0,  282,    0,
    0,    0,  283,    0,    0,  284,    0,    0,    0,    0,
    0,    0,  185,  285,  286,  287,  288,    0,    0,    0,
    0,    0,    0, -217,    0,    0, -229,  293,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,
};
static const YYINT yyrindex[] = {                         0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,  549,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
  550,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,   58,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,   60,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,   62,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,
};
#if YYBTYACC
static const YYINT yycindex[] = {                         0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    0,    0,
};
#endif
static const YYINT yygindex[] = {                         0,
    0,  536,  -62,    0,  537,  143,   -5,    0,    0,    0,
    0,    0,    0,    0,    0,    0,  503,  499,    0,  477,
  320,  480,    0,  309,  290,  476,  474,    0,  475,  478,
  289,    0,  291,  277, -277,    0,    0,  181,    0,  186,
  473,  -98,    0,  449, -122,    0,    0,    0,  442, -129,
    0,    0,  424, -145,    0,    0,    0,
};
#define YYTABLESIZE 580
static const YYINT yytable[] = {                        169,
  215,  223,  231,  161,  325,  236,  337,  336,  157,  338,
   43,  228,  339,   57,   57,   53,   53,   26,  212,  206,
  170,  163,  165,  171,  159,  279,  242,   44,   31,  243,
  155,  279,   29,  217,   30,   43,   62,  338,  216,   32,
  339,   26,  214,  279,   85,   86,   87,  245,  270,  340,
  246,  271,  399,   33,   94,   95,   96,   97,   34,  335,
   85,   86,   87,  224,  280,  388,   85,   86,   87,  336,
  280,  232,  252,  253,  128,  129,  130,  340,   94,   95,
   96,   97,  280,  374,  376,  230,  375,  377,  236,  309,
  237,  238,  170,  162,   62,  171,  158,  341,  223,  231,
  342,  343,  344,   27,   58,   58,   35,   59,   59,   54,
   54,  164,   45,  281,  215,  156,  282,  283,  284,  281,
  218,   36,  282,  283,  284,  341,  167,  168,  342,  343,
  344,  281,  199,  233,  282,  283,  284,  380,  295,   37,
  381,  382,  383,    1,    2,    3,    4,    5,  128,  129,
  130,  194,  128,  129,  130,   62,  128,  129,  130,   38,
  235,    6,    7,    8,  380,  190,   39,  381,  382,  383,
  200,  201,  202,   40,   94,   95,   96,   97,   88,   98,
  123,  131,  150,    9,  200,  201,  202,   47,  313,   48,
   94,   95,   96,   97,   10,  254,  253,  255,  253,   11,
  135,  136,  137,  138,  139,  140,  141,  142,  143,  144,
  145,  146,  147,  148,  149,  333,   62,  256,  253,  257,
  253,   12,  258,  253,   49,   13,   50,  135,  136,  137,
  138,  139,  140,  141,  142,  143,  144,  145,  146,  147,
  148,  149,  259,  253,  260,  253,  261,  253,  262,  253,
  263,  253,  264,  253,  368,  135,  136,  137,  138,  139,
  140,  141,  142,  143,  144,  145,  146,  147,  148,  149,
  265,  253,  266,  253,   51,    6,    7,    8,  267,  253,
  268,  253,  135,  136,  137,  138,  139,  140,  141,  142,
  143,  144,  145,  146,  147,  148,  149,    9,   52,  220,
  269,  253,  272,  273,  274,  273,  288,  289,   10,  299,
  300,   26,  197,   11,  306,  307,  316,  317,  386,  387,
  222,   92,   92,   91,   91,  109,  109,  198,  208,  225,
  226,  241,  240,  244,  247,   12,  248,  249,  250,   13,
  102,  103,  104,  105,  106,  107,  108,  109,  110,  111,
  112,  113,  114,  115,  116,  117,  118,  119,  120,  121,
  122,  102,  103,  104,  105,  106,  107,  108,  109,  110,
  111,  112,  113,  114,  115,  116,  117,  118,  119,  120,
  121,  122,  302,  174,  175,  176,  177,  178,  179,  180,
  181,  182,  183,  184,  185,  186,  187,  188,  189,  251,
  275,  276,  277,  278,   62,  290,  292,  291,  293,  294,
  296,  297,  301,  298,  304,  305,  303,  308,  310,  311,
  312,  315,  318,  102,  103,  104,  105,  106,  107,  108,
  109,  110,  111,  112,  113,  114,  115,  116,  117,  118,
  119,  120,  121,  122,  102,  103,  104,  105,  106,  107,
  108,  109,  110,  111,  112,  113,  114,  115,  116,  117,
  118,  119,  120,  121,  122,  195,  314,  319,  324,  320,
   63,   64,   65,   66,   67,   68,   69,   70,   71,   72,
   73,   74,   75,   76,   77,   78,   79,   80,   81,   62,
  328,  321,  329,   63,   64,   65,   66,   67,   68,   69,
   70,   71,   72,   73,   74,   75,   76,   77,   78,   79,
   80,   81,  331,  322,  332,  323,  334,  350,  351,  352,
  353,  354,  355,  356,  357,  358,  360,  359,  361,  362,
  363,  364,  365,  366,  367,  369,  370,  371,  372,  394,
  373,  378,  379,  389,  390,  391,  392,  393,    2,    1,
   41,   42,  395,  396,  397,  398,  402,  160,  166,  196,
  193,  327,  330,  207,  209,  210,  349,  401,  211,  400,
  213,  221,  229,  234,    0,    0,  347,    0,    0,  348,
};
static const YYINT yycheck[] = {                         62,
   99,  124,  132,  267,  267,  151,  264,  285,  267,  267,
   16,  273,  270,  264,  264,  264,  264,  270,  273,  273,
  355,  267,  273,  358,  273,  267,  355,  270,  355,  358,
  270,  267,  357,  270,  357,   41,  274,  267,  101,  355,
  270,  270,  273,  267,  298,  299,  300,  355,  355,  307,
  358,  358,  270,  264,  309,  310,  311,  312,  264,  301,
  298,  299,  300,  126,  306,  301,  298,  299,  300,  347,
  306,  134,  264,  265,  336,  337,  338,  307,  309,  310,
  311,  312,  306,  355,  355,  273,  358,  358,  234,  273,
  153,  154,  355,  357,  274,  358,  355,  355,  221,  229,
  358,  359,  360,  356,  355,  355,  264,  358,  358,  358,
  358,  357,  355,  355,  213,  355,  358,  359,  360,  355,
  357,  264,  358,  359,  360,  355,  355,  356,  358,  359,
  360,  355,  264,  273,  358,  359,  360,  355,  273,  264,
  358,  359,  360,  257,  258,  259,  260,  261,  336,  337,
  338,  273,  336,  337,  338,  274,  336,  337,  338,  264,
  273,  275,  276,  277,  355,  269,  264,  358,  359,  360,
  302,  303,  304,  264,  309,  310,  311,  312,   36,   37,
   38,   39,   40,  297,  302,  303,  304,  264,  273,  264,
  309,  310,  311,  312,  308,  264,  265,  264,  265,  313,
  340,  341,  342,  343,  344,  345,  346,  347,  348,  349,
  350,  351,  352,  353,  354,  278,  274,  264,  265,  264,
  265,  335,  264,  265,  264,  339,  264,  340,  341,  342,
  343,  344,  345,  346,  347,  348,  349,  350,  351,  352,
  353,  354,  264,  265,  264,  265,  264,  265,  264,  265,
  264,  265,  264,  265,  317,  340,  341,  342,  343,  344,
  345,  346,  347,  348,  349,  350,  351,  352,  353,  354,
  264,  265,  264,  265,  264,  275,  276,  277,  264,  265,
  264,  265,  340,  341,  342,  343,  344,  345,  346,  347,
  348,  349,  350,  351,  352,  353,  354,  297,  264,  273,
  264,  265,  264,  265,  264,  265,  264,  265,  308,  264,
  265,  270,  358,  313,  264,  265,  264,  265,  264,  265,
  273,  264,  265,  264,  265,  264,  265,  358,  273,  357,
  357,  275,  358,  264,  264,  335,  276,  264,  264,  339,
  314,  315,  316,  317,  318,  319,  320,  321,  322,  323,
  324,  325,  326,  327,  328,  329,  330,  331,  332,  333,
  334,  314,  315,  316,  317,  318,  319,  320,  321,  322,
  323,  324,  325,  326,  327,  328,  329,  330,  331,  332,
  333,  334,  273,   64,   65,   66,   67,   68,   69,   70,
   71,   72,   73,   74,   75,   76,   77,   78,   79,  264,
  277,  277,  264,  305,  274,  266,  273,  297,  297,  308,
  308,  264,  313,  270,  264,  264,  313,  335,  335,  264,
  335,  264,  355,  314,  315,  316,  317,  318,  319,  320,
  321,  322,  323,  324,  325,  326,  327,  328,  329,  330,
  331,  332,  333,  334,  314,  315,  316,  317,  318,  319,
  320,  321,  322,  323,  324,  325,  326,  327,  328,  329,
  330,  331,  332,  333,  334,  273,  339,  264,  264,  357,
  278,  279,  280,  281,  282,  283,  284,  285,  286,  287,
  288,  289,  290,  291,  292,  293,  294,  295,  296,  274,
  266,  357,  266,  278,  279,  280,  281,  282,  283,  284,
  285,  286,  287,  288,  289,  290,  291,  292,  293,  294,
  295,  296,  264,  357,  264,  357,  264,  264,  297,  264,
  264,  308,  264,  264,  357,  264,  264,  313,  357,  264,
  335,  264,  264,  335,  264,  264,  264,  264,  264,  355,
  265,  264,  264,  264,  264,  264,  264,  264,    0,    0,
   15,   15,  268,  268,  268,  268,  264,   55,   60,   83,
   81,  253,  273,   88,   91,   91,  290,  387,   91,  384,
   98,  123,  131,  150,   -1,   -1,  288,   -1,   -1,  289,
};
#if YYBTYACC
static const YYINT yyctable[] = {                        -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
};
#endif
#define YYFINAL 14
#ifndef YYDEBUG
#define YYDEBUG 0
#endif
#define YYMAXTOKEN 360
#define YYUNDFTOKEN 420
#define YYTRANSLATE(a) ((a) > YYMAXTOKEN ? YYUNDFTOKEN : (a))
#if YYDEBUG
static const char *const yyname[] = {

"$end",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"error","T_CODE_SET","T_MB_CUR_MAX",
"T_MB_CUR_MIN","T_COM_CHAR","T_ESC_CHAR","T_LT","T_GT","T_NL","T_SEMI",
"T_COMMA","T_ELLIPSIS","T_RPAREN","T_LPAREN","T_QUOTE","T_NULL","T_WS","T_END",
"T_COPY","T_CHARMAP","T_WIDTH","T_CTYPE","T_ISUPPER","T_ISLOWER","T_ISALPHA",
"T_ISDIGIT","T_ISPUNCT","T_ISXDIGIT","T_ISSPACE","T_ISPRINT","T_ISGRAPH",
"T_ISBLANK","T_ISCNTRL","T_ISALNUM","T_ISSPECIAL","T_ISPHONOGRAM",
"T_ISIDEOGRAM","T_ISENGLISH","T_ISNUMBER","T_TOUPPER","T_TOLOWER","T_COLLATE",
"T_COLLATING_SYMBOL","T_COLLATING_ELEMENT","T_ORDER_START","T_ORDER_END",
"T_FORWARD","T_BACKWARD","T_POSITION","T_FROM","T_UNDEFINED","T_IGNORE",
"T_MESSAGES","T_YESSTR","T_NOSTR","T_YESEXPR","T_NOEXPR","T_MONETARY",
"T_INT_CURR_SYMBOL","T_CURRENCY_SYMBOL","T_MON_DECIMAL_POINT",
"T_MON_THOUSANDS_SEP","T_POSITIVE_SIGN","T_NEGATIVE_SIGN","T_MON_GROUPING",
"T_INT_FRAC_DIGITS","T_FRAC_DIGITS","T_P_CS_PRECEDES","T_P_SEP_BY_SPACE",
"T_N_CS_PRECEDES","T_N_SEP_BY_SPACE","T_P_SIGN_POSN","T_N_SIGN_POSN",
"T_INT_P_CS_PRECEDES","T_INT_N_CS_PRECEDES","T_INT_P_SEP_BY_SPACE",
"T_INT_N_SEP_BY_SPACE","T_INT_P_SIGN_POSN","T_INT_N_SIGN_POSN","T_NUMERIC",
"T_DECIMAL_POINT","T_THOUSANDS_SEP","T_GROUPING","T_TIME","T_ABDAY","T_DAY",
"T_ABMON","T_MON","T_ERA","T_ERA_D_FMT","T_ERA_T_FMT","T_ERA_D_T_FMT",
"T_ALT_DIGITS","T_D_T_FMT","T_D_FMT","T_T_FMT","T_AM_PM","T_T_FMT_AMPM",
"T_DATE_FMT","T_CHAR","T_NAME","T_NUMBER","T_SYMBOL","T_COLLSYM","T_COLLELEM",
"$accept","localedef","setting_list","categories","string","charlist","setting",
"copycat","category","charmap","messages","monetary","ctype","collate",
"numeric","time","charmap_list","width_list","charmap_entry","width_entry",
"ctype_list","ctype_kw","cc_list","conv_list","cc_range_end","cc_char",
"conv_pair","coll_details","coll_order","coll_optional","coll_symbols",
"coll_elements","order_list","order_args","order_arg","order_dir","order_item",
"order_itemkw","order_weights","order_weight","order_str","order_stritem",
"messages_list","messages_item","messages_kw","monetary_list","monetary_kw",
"monetary_strkw","monetary_numkw","mon_group_list","numeric_list",
"numeric_item","numeric_strkw","group_list","time_kwlist","time_kw",
"time_strkw","time_listkw","time_list","illegal-symbol",
};
static const char *const yyrule[] = {
"$accept : localedef",
"localedef : setting_list categories",
"localedef : categories",
"string : T_QUOTE charlist T_QUOTE",
"string : T_QUOTE T_QUOTE",
"charlist : charlist T_CHAR",
"charlist : T_CHAR",
"setting_list : setting_list setting",
"setting_list : setting",
"setting : T_COM_CHAR T_CHAR T_NL",
"setting : T_ESC_CHAR T_CHAR T_NL",
"setting : T_MB_CUR_MAX T_NUMBER T_NL",
"setting : T_MB_CUR_MIN T_NUMBER T_NL",
"setting : T_CODE_SET string T_NL",
"setting : T_CODE_SET T_NAME T_NL",
"copycat : T_COPY T_NAME T_NL",
"copycat : T_COPY string T_NL",
"copycat : T_COPY T_CHAR T_NL",
"categories : categories category",
"categories : category",
"category : charmap",
"category : messages",
"category : monetary",
"category : ctype",
"category : collate",
"category : numeric",
"category : time",
"charmap : T_CHARMAP T_NL charmap_list T_END T_CHARMAP T_NL",
"charmap : T_WIDTH T_NL width_list T_END T_WIDTH T_NL",
"charmap_list : charmap_list charmap_entry",
"charmap_list : charmap_entry",
"charmap_entry : T_SYMBOL T_CHAR",
"charmap_entry : T_SYMBOL T_ELLIPSIS T_SYMBOL T_CHAR",
"charmap_entry : T_NL",
"width_list : width_list width_entry",
"width_list : width_entry",
"width_entry : T_CHAR T_NUMBER T_NL",
"width_entry : T_SYMBOL T_NUMBER T_NL",
"width_entry : T_CHAR T_ELLIPSIS T_CHAR T_NUMBER T_NL",
"width_entry : T_SYMBOL T_ELLIPSIS T_SYMBOL T_NUMBER T_NL",
"width_entry : T_CHAR T_ELLIPSIS T_SYMBOL T_NUMBER T_NL",
"width_entry : T_SYMBOL T_ELLIPSIS T_CHAR T_NUMBER T_NL",
"width_entry : T_NL",
"ctype : T_CTYPE T_NL ctype_list T_END T_CTYPE T_NL",
"ctype : T_CTYPE T_NL copycat T_END T_CTYPE T_NL",
"ctype_list : ctype_list ctype_kw",
"ctype_list : ctype_kw",
"ctype_kw : T_ISUPPER cc_list T_NL",
"ctype_kw : T_ISLOWER cc_list T_NL",
"ctype_kw : T_ISALPHA cc_list T_NL",
"ctype_kw : T_ISDIGIT cc_list T_NL",
"ctype_kw : T_ISPUNCT cc_list T_NL",
"ctype_kw : T_ISXDIGIT cc_list T_NL",
"ctype_kw : T_ISSPACE cc_list T_NL",
"ctype_kw : T_ISPRINT cc_list T_NL",
"ctype_kw : T_ISGRAPH cc_list T_NL",
"ctype_kw : T_ISBLANK cc_list T_NL",
"ctype_kw : T_ISCNTRL cc_list T_NL",
"ctype_kw : T_ISALNUM cc_list T_NL",
"ctype_kw : T_ISSPECIAL cc_list T_NL",
"ctype_kw : T_ISENGLISH cc_list T_NL",
"ctype_kw : T_ISNUMBER cc_list T_NL",
"ctype_kw : T_ISIDEOGRAM cc_list T_NL",
"ctype_kw : T_ISPHONOGRAM cc_list T_NL",
"ctype_kw : T_TOUPPER conv_list T_NL",
"ctype_kw : T_TOLOWER conv_list T_NL",
"cc_list : cc_list T_SEMI cc_range_end",
"cc_list : cc_list T_SEMI cc_char",
"cc_list : cc_char",
"cc_range_end : T_ELLIPSIS T_SEMI T_CHAR",
"cc_char : T_CHAR",
"cc_char : T_SYMBOL",
"conv_list : conv_list T_SEMI conv_pair",
"conv_list : conv_pair",
"conv_pair : T_LPAREN T_CHAR T_COMMA T_CHAR T_RPAREN",
"conv_pair : T_LPAREN T_SYMBOL T_COMMA T_CHAR T_RPAREN",
"conv_pair : T_LPAREN T_SYMBOL T_COMMA T_SYMBOL T_RPAREN",
"conv_pair : T_LPAREN T_CHAR T_COMMA T_SYMBOL T_RPAREN",
"collate : T_COLLATE T_NL coll_details T_END T_COLLATE T_NL",
"collate : T_COLLATE T_NL copycat T_END T_COLLATE T_NL",
"collate : T_COLLATE T_NL copycat coll_details T_END T_COLLATE T_NL",
"coll_details : coll_order",
"coll_details : coll_optional coll_order",
"coll_optional : coll_optional coll_symbols",
"coll_optional : coll_optional coll_elements",
"coll_optional : coll_symbols",
"coll_optional : coll_elements",
"coll_symbols : T_COLLATING_SYMBOL T_SYMBOL T_NL",
"coll_elements : T_COLLATING_ELEMENT T_SYMBOL T_FROM string T_NL",
"coll_order : T_ORDER_START T_NL order_list T_ORDER_END T_NL",
"coll_order : T_ORDER_START order_args T_NL order_list T_ORDER_END T_NL",
"order_args : order_args T_SEMI order_arg",
"order_args : order_arg",
"order_arg : order_arg T_COMMA order_dir",
"order_arg : order_dir",
"order_dir : T_FORWARD",
"order_dir : T_BACKWARD",
"order_dir : T_POSITION",
"order_list : order_list order_item",
"order_list : order_item",
"order_item : T_COLLSYM T_NL",
"order_item : order_itemkw T_NL",
"order_item : order_itemkw order_weights T_NL",
"order_itemkw : T_CHAR",
"order_itemkw : T_ELLIPSIS",
"order_itemkw : T_COLLELEM",
"order_itemkw : T_UNDEFINED",
"order_itemkw : T_SYMBOL",
"order_weights : order_weights T_SEMI order_weight",
"order_weights : order_weights T_SEMI",
"order_weights : order_weight",
"order_weight : T_COLLELEM",
"order_weight : T_COLLSYM",
"order_weight : T_CHAR",
"order_weight : T_ELLIPSIS",
"order_weight : T_IGNORE",
"order_weight : T_SYMBOL",
"order_weight : T_QUOTE order_str T_QUOTE",
"order_str : order_str order_stritem",
"order_str : order_stritem",
"order_stritem : T_CHAR",
"order_stritem : T_COLLSYM",
"order_stritem : T_COLLELEM",
"order_stritem : T_SYMBOL",
"messages : T_MESSAGES T_NL messages_list T_END T_MESSAGES T_NL",
"messages : T_MESSAGES T_NL copycat T_END T_MESSAGES T_NL",
"messages : T_MESSAGES T_NL copycat messages_list T_END T_MESSAGES T_NL",
"messages_list : messages_list messages_item",
"messages_list : messages_item",
"messages_kw : T_YESSTR",
"messages_kw : T_NOSTR",
"messages_kw : T_YESEXPR",
"messages_kw : T_NOEXPR",
"messages_item : messages_kw string T_NL",
"monetary : T_MONETARY T_NL monetary_list T_END T_MONETARY T_NL",
"monetary : T_MONETARY T_NL copycat T_END T_MONETARY T_NL",
"monetary : T_MONETARY T_NL copycat monetary_list T_END T_MONETARY T_NL",
"monetary_list : monetary_list monetary_kw",
"monetary_list : monetary_kw",
"monetary_strkw : T_INT_CURR_SYMBOL",
"monetary_strkw : T_CURRENCY_SYMBOL",
"monetary_strkw : T_MON_DECIMAL_POINT",
"monetary_strkw : T_MON_THOUSANDS_SEP",
"monetary_strkw : T_POSITIVE_SIGN",
"monetary_strkw : T_NEGATIVE_SIGN",
"monetary_numkw : T_INT_FRAC_DIGITS",
"monetary_numkw : T_FRAC_DIGITS",
"monetary_numkw : T_P_CS_PRECEDES",
"monetary_numkw : T_P_SEP_BY_SPACE",
"monetary_numkw : T_N_CS_PRECEDES",
"monetary_numkw : T_N_SEP_BY_SPACE",
"monetary_numkw : T_P_SIGN_POSN",
"monetary_numkw : T_N_SIGN_POSN",
"monetary_numkw : T_INT_P_CS_PRECEDES",
"monetary_numkw : T_INT_N_CS_PRECEDES",
"monetary_numkw : T_INT_P_SEP_BY_SPACE",
"monetary_numkw : T_INT_N_SEP_BY_SPACE",
"monetary_numkw : T_INT_P_SIGN_POSN",
"monetary_numkw : T_INT_N_SIGN_POSN",
"monetary_kw : monetary_strkw string T_NL",
"monetary_kw : monetary_numkw T_NUMBER T_NL",
"monetary_kw : T_MON_GROUPING mon_group_list T_NL",
"monetary_kw : T_MON_GROUPING T_QUOTE T_QUOTE T_NL",
"mon_group_list : T_NUMBER",
"mon_group_list : mon_group_list T_SEMI T_NUMBER",
"numeric : T_NUMERIC T_NL numeric_list T_END T_NUMERIC T_NL",
"numeric : T_NUMERIC T_NL copycat T_END T_NUMERIC T_NL",
"numeric : T_NUMERIC T_NL copycat numeric_list T_END T_NUMERIC T_NL",
"numeric_list : numeric_list numeric_item",
"numeric_list : numeric_item",
"numeric_item : numeric_strkw string T_NL",
"numeric_item : T_GROUPING group_list T_NL",
"numeric_strkw : T_DECIMAL_POINT",
"numeric_strkw : T_THOUSANDS_SEP",
"group_list : T_NUMBER",
"group_list : group_list T_SEMI T_NUMBER",
"time : T_TIME T_NL time_kwlist T_END T_TIME T_NL",
"time : T_TIME T_NL copycat T_END T_NUMERIC T_NL",
"time : T_TIME T_NL copycat time_kwlist T_END T_NUMERIC T_NL",
"time_kwlist : time_kwlist time_kw",
"time_kwlist : time_kw",
"time_kw : time_strkw string T_NL",
"time_kw : time_listkw time_list T_NL",
"time_listkw : T_ABDAY",
"time_listkw : T_DAY",
"time_listkw : T_ABMON",
"time_listkw : T_MON",
"time_listkw : T_ERA",
"time_listkw : T_ALT_DIGITS",
"time_listkw : T_AM_PM",
"time_strkw : T_ERA_D_T_FMT",
"time_strkw : T_ERA_T_FMT",
"time_strkw : T_ERA_D_FMT",
"time_strkw : T_D_T_FMT",
"time_strkw : T_D_FMT",
"time_strkw : T_T_FMT",
"time_strkw : T_T_FMT_AMPM",
"time_strkw : T_DATE_FMT",
"time_list : time_list T_SEMI string",
"time_list : string",

};
#endif

#if YYDEBUG
int      yydebug;
#endif

int      yyerrflag;
int      yychar;
YYSTYPE  yyval;
YYSTYPE  yylval;
int      yynerrs;

#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
YYLTYPE  yyloc; /* position returned by actions */
YYLTYPE  yylloc; /* position from the lexer */
#endif

#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
#ifndef YYLLOC_DEFAULT
#define YYLLOC_DEFAULT(loc, rhs, n) \
do \
{ \
    if (n == 0) \
    { \
        (loc).first_line   = YYRHSLOC(rhs, 0).last_line; \
        (loc).first_column = YYRHSLOC(rhs, 0).last_column; \
        (loc).last_line    = YYRHSLOC(rhs, 0).last_line; \
        (loc).last_column  = YYRHSLOC(rhs, 0).last_column; \
    } \
    else \
    { \
        (loc).first_line   = YYRHSLOC(rhs, 1).first_line; \
        (loc).first_column = YYRHSLOC(rhs, 1).first_column; \
        (loc).last_line    = YYRHSLOC(rhs, n).last_line; \
        (loc).last_column  = YYRHSLOC(rhs, n).last_column; \
    } \
} while (0)
#endif /* YYLLOC_DEFAULT */
#endif /* defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED) */
#if YYBTYACC

#ifndef YYLVQUEUEGROWTH
#define YYLVQUEUEGROWTH 32
#endif
#endif /* YYBTYACC */

/* define the initial stack-sizes */
#ifdef YYSTACKSIZE
#undef YYMAXDEPTH
#define YYMAXDEPTH  YYSTACKSIZE
#else
#ifdef YYMAXDEPTH
#define YYSTACKSIZE YYMAXDEPTH
#else
#define YYSTACKSIZE 10000
#define YYMAXDEPTH  10000
#endif
#endif

#ifndef YYINITSTACKSIZE
#define YYINITSTACKSIZE 200
#endif

typedef struct {
    unsigned stacksize;
    YYINT    *s_base;
    YYINT    *s_mark;
    YYINT    *s_last;
    YYSTYPE  *l_base;
    YYSTYPE  *l_mark;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    YYLTYPE  *p_base;
    YYLTYPE  *p_mark;
#endif
} YYSTACKDATA;
#if YYBTYACC

struct YYParseState_s
{
    struct YYParseState_s *save;    /* Previously saved parser state */
    YYSTACKDATA            yystack; /* saved parser stack */
    int                    state;   /* saved parser state */
    int                    errflag; /* saved error recovery status */
    int                    lexeme;  /* saved index of the conflict lexeme in the lexical queue */
    YYINT                  ctry;    /* saved index in yyctable[] for this conflict */
};
typedef struct YYParseState_s YYParseState;
#endif /* YYBTYACC */
/* variables for the parser stack */
static YYSTACKDATA yystack;
#if YYBTYACC

/* Current parser state */
static YYParseState *yyps = 0;

/* yypath != NULL: do the full parse, starting at *yypath parser state. */
static YYParseState *yypath = 0;

/* Base of the lexical value queue */
static YYSTYPE *yylvals = 0;

/* Current position at lexical value queue */
static YYSTYPE *yylvp = 0;

/* End position of lexical value queue */
static YYSTYPE *yylve = 0;

/* The last allocated position at the lexical value queue */
static YYSTYPE *yylvlim = 0;

#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
/* Base of the lexical position queue */
static YYLTYPE *yylpsns = 0;

/* Current position at lexical position queue */
static YYLTYPE *yylpp = 0;

/* End position of lexical position queue */
static YYLTYPE *yylpe = 0;

/* The last allocated position at the lexical position queue */
static YYLTYPE *yylplim = 0;
#endif

/* Current position at lexical token queue */
static YYINT  *yylexp = 0;

static YYINT  *yylexemes = 0;
#endif /* YYBTYACC */

/* For use in generated program */
#define yydepth (int)(yystack.s_mark - yystack.s_base)
#if YYBTYACC
#define yytrial (yyps->save)
#endif /* YYBTYACC */

#if YYDEBUG
#include <stdio.h>	/* needed for printf */
#endif

#include <stdlib.h>	/* needed for malloc, etc */
#include <string.h>	/* needed for memset */

/* allocate initial stack or double stack size, up to YYMAXDEPTH */
static int yygrowstack(YYSTACKDATA *data)
{
    int i;
    unsigned newsize;
    YYINT *newss;
    YYSTYPE *newvs;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    YYLTYPE *newps;
#endif

    if ((newsize = data->stacksize) == 0)
        newsize = YYINITSTACKSIZE;
    else if (newsize >= YYMAXDEPTH)
        return YYENOMEM;
    else if ((newsize *= 2) > YYMAXDEPTH)
        newsize = YYMAXDEPTH;

    i = (int) (data->s_mark - data->s_base);
    newss = (YYINT *)realloc(data->s_base, newsize * sizeof(*newss));
    if (newss == 0)
        return YYENOMEM;

    data->s_base = newss;
    data->s_mark = newss + i;

    newvs = (YYSTYPE *)realloc(data->l_base, newsize * sizeof(*newvs));
    if (newvs == 0)
        return YYENOMEM;

    data->l_base = newvs;
    data->l_mark = newvs + i;

#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    newps = (YYLTYPE *)realloc(data->p_base, newsize * sizeof(*newps));
    if (newps == 0)
        return YYENOMEM;

    data->p_base = newps;
    data->p_mark = newps + i;
#endif

    data->stacksize = newsize;
    data->s_last = data->s_base + newsize - 1;

#if YYDEBUG
    if (yydebug)
        fprintf(stderr, "%sdebug: stack size increased to %d\n", YYPREFIX, newsize);
#endif
    return 0;
}

#if YYPURE || defined(YY_NO_LEAKS)
static void yyfreestack(YYSTACKDATA *data)
{
    free(data->s_base);
    free(data->l_base);
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    free(data->p_base);
#endif
    memset(data, 0, sizeof(*data));
}
#else
#define yyfreestack(data) /* nothing */
#endif /* YYPURE || defined(YY_NO_LEAKS) */
#if YYBTYACC

static YYParseState *
yyNewState(unsigned size)
{
    YYParseState *p = (YYParseState *) malloc(sizeof(YYParseState));
    if (p == NULL) return NULL;

    p->yystack.stacksize = size;
    if (size == 0)
    {
        p->yystack.s_base = NULL;
        p->yystack.l_base = NULL;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        p->yystack.p_base = NULL;
#endif
        return p;
    }
    p->yystack.s_base    = (YYINT *) malloc(size * sizeof(YYINT));
    if (p->yystack.s_base == NULL) return NULL;
    p->yystack.l_base    = (YYSTYPE *) malloc(size * sizeof(YYSTYPE));
    if (p->yystack.l_base == NULL) return NULL;
    memset(p->yystack.l_base, 0, size * sizeof(YYSTYPE));
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    p->yystack.p_base    = (YYLTYPE *) malloc(size * sizeof(YYLTYPE));
    if (p->yystack.p_base == NULL) return NULL;
    memset(p->yystack.p_base, 0, size * sizeof(YYLTYPE));
#endif

    return p;
}

static void
yyFreeState(YYParseState *p)
{
    yyfreestack(&p->yystack);
    free(p);
}
#endif /* YYBTYACC */

#define YYABORT  goto yyabort
#define YYREJECT goto yyabort
#define YYACCEPT goto yyaccept
#define YYERROR  goto yyerrlab
#if YYBTYACC
#define YYVALID        do { if (yyps->save)            goto yyvalid; } while(0)
#define YYVALID_NESTED do { if (yyps->save && \
                                yyps->save->save == 0) goto yyvalid; } while(0)
#endif /* YYBTYACC */

int
YYPARSE_DECL()
{
    int yym, yyn, yystate, yyresult;
#if YYBTYACC
    int yynewerrflag;
    YYParseState *yyerrctx = NULL;
#endif /* YYBTYACC */
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    YYLTYPE  yyerror_loc_range[3]; /* position of error start/end (0 unused) */
#endif
#if YYDEBUG
    const char *yys;

    if ((yys = getenv("YYDEBUG")) != 0)
    {
        yyn = *yys;
        if (yyn >= '0' && yyn <= '9')
            yydebug = yyn - '0';
    }
    if (yydebug)
        fprintf(stderr, "%sdebug[<# of symbols on state stack>]\n", YYPREFIX);
#endif
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    memset(yyerror_loc_range, 0, sizeof(yyerror_loc_range));
#endif

#if YYBTYACC
    yyps = yyNewState(0); if (yyps == 0) goto yyenomem;
    yyps->save = 0;
#endif /* YYBTYACC */
    yym = 0;
    /* yyn is set below */
    yynerrs = 0;
    yyerrflag = 0;
    yychar = YYEMPTY;
    yystate = 0;

#if YYPURE
    memset(&yystack, 0, sizeof(yystack));
#endif

    if (yystack.s_base == NULL && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
    yystack.s_mark = yystack.s_base;
    yystack.l_mark = yystack.l_base;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    yystack.p_mark = yystack.p_base;
#endif
    yystate = 0;
    *yystack.s_mark = 0;

yyloop:
    if ((yyn = yydefred[yystate]) != 0) goto yyreduce;
    if (yychar < 0)
    {
#if YYBTYACC
        do {
        if (yylvp < yylve)
        {
            /* we're currently re-reading tokens */
            yylval = *yylvp++;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            yylloc = *yylpp++;
#endif
            yychar = *yylexp++;
            break;
        }
        if (yyps->save)
        {
            /* in trial mode; save scanner results for future parse attempts */
            if (yylvp == yylvlim)
            {   /* Enlarge lexical value queue */
                size_t p = (size_t) (yylvp - yylvals);
                size_t s = (size_t) (yylvlim - yylvals);

                s += YYLVQUEUEGROWTH;
                if ((yylexemes = (YYINT *)realloc(yylexemes, s * sizeof(YYINT))) == NULL) goto yyenomem;
                if ((yylvals   = (YYSTYPE *)realloc(yylvals, s * sizeof(YYSTYPE))) == NULL) goto yyenomem;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                if ((yylpsns   = (YYLTYPE *)realloc(yylpsns, s * sizeof(YYLTYPE))) == NULL) goto yyenomem;
#endif
                yylvp   = yylve = yylvals + p;
                yylvlim = yylvals + s;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                yylpp   = yylpe = yylpsns + p;
                yylplim = yylpsns + s;
#endif
                yylexp  = yylexemes + p;
            }
            *yylexp = (YYINT) YYLEX;
            *yylvp++ = yylval;
            yylve++;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            *yylpp++ = yylloc;
            yylpe++;
#endif
            yychar = *yylexp++;
            break;
        }
        /* normal operation, no conflict encountered */
#endif /* YYBTYACC */
        yychar = YYLEX;
#if YYBTYACC
        } while (0);
#endif /* YYBTYACC */
        if (yychar < 0) yychar = YYEOF;
#if YYDEBUG
        if (yydebug)
        {
            if ((yys = yyname[YYTRANSLATE(yychar)]) == NULL) yys = yyname[YYUNDFTOKEN];
            fprintf(stderr, "%s[%d]: state %d, reading token %d (%s)",
                            YYDEBUGSTR, yydepth, yystate, yychar, yys);
#ifdef YYSTYPE_TOSTRING
#if YYBTYACC
            if (!yytrial)
#endif /* YYBTYACC */
                fprintf(stderr, " <%s>", YYSTYPE_TOSTRING(yychar, yylval));
#endif
            fputc('\n', stderr);
        }
#endif
    }
#if YYBTYACC

    /* Do we have a conflict? */
    if (((yyn = yycindex[yystate]) != 0) && (yyn += yychar) >= 0 &&
        yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yychar)
    {
        YYINT ctry;

        if (yypath)
        {
            YYParseState *save;
#if YYDEBUG
            if (yydebug)
                fprintf(stderr, "%s[%d]: CONFLICT in state %d: following successful trial parse\n",
                                YYDEBUGSTR, yydepth, yystate);
#endif
            /* Switch to the next conflict context */
            save = yypath;
            yypath = save->save;
            save->save = NULL;
            ctry = save->ctry;
            if (save->state != yystate) YYABORT;
            yyFreeState(save);

        }
        else
        {

            /* Unresolved conflict - start/continue trial parse */
            YYParseState *save;
#if YYDEBUG
            if (yydebug)
            {
                fprintf(stderr, "%s[%d]: CONFLICT in state %d. ", YYDEBUGSTR, yydepth, yystate);
                if (yyps->save)
                    fputs("ALREADY in conflict, continuing trial parse.\n", stderr);
                else
                    fputs("Starting trial parse.\n", stderr);
            }
#endif
            save                  = yyNewState((unsigned)(yystack.s_mark - yystack.s_base + 1));
            if (save == NULL) goto yyenomem;
            save->save            = yyps->save;
            save->state           = yystate;
            save->errflag         = yyerrflag;
            save->yystack.s_mark  = save->yystack.s_base + (yystack.s_mark - yystack.s_base);
            memcpy (save->yystack.s_base, yystack.s_base, (size_t) (yystack.s_mark - yystack.s_base + 1) * sizeof(YYINT));
            save->yystack.l_mark  = save->yystack.l_base + (yystack.l_mark - yystack.l_base);
            memcpy (save->yystack.l_base, yystack.l_base, (size_t) (yystack.l_mark - yystack.l_base + 1) * sizeof(YYSTYPE));
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            save->yystack.p_mark  = save->yystack.p_base + (yystack.p_mark - yystack.p_base);
            memcpy (save->yystack.p_base, yystack.p_base, (size_t) (yystack.p_mark - yystack.p_base + 1) * sizeof(YYLTYPE));
#endif
            ctry                  = yytable[yyn];
            if (yyctable[ctry] == -1)
            {
#if YYDEBUG
                if (yydebug && yychar >= YYEOF)
                    fprintf(stderr, "%s[%d]: backtracking 1 token\n", YYDEBUGSTR, yydepth);
#endif
                ctry++;
            }
            save->ctry = ctry;
            if (yyps->save == NULL)
            {
                /* If this is a first conflict in the stack, start saving lexemes */
                if (!yylexemes)
                {
                    yylexemes = (YYINT *) malloc((YYLVQUEUEGROWTH) * sizeof(YYINT));
                    if (yylexemes == NULL) goto yyenomem;
                    yylvals   = (YYSTYPE *) malloc((YYLVQUEUEGROWTH) * sizeof(YYSTYPE));
                    if (yylvals == NULL) goto yyenomem;
                    yylvlim   = yylvals + YYLVQUEUEGROWTH;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                    yylpsns   = (YYLTYPE *) malloc((YYLVQUEUEGROWTH) * sizeof(YYLTYPE));
                    if (yylpsns == NULL) goto yyenomem;
                    yylplim   = yylpsns + YYLVQUEUEGROWTH;
#endif
                }
                if (yylvp == yylve)
                {
                    yylvp  = yylve = yylvals;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                    yylpp  = yylpe = yylpsns;
#endif
                    yylexp = yylexemes;
                    if (yychar >= YYEOF)
                    {
                        *yylve++ = yylval;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                        *yylpe++ = yylloc;
#endif
                        *yylexp  = (YYINT) yychar;
                        yychar   = YYEMPTY;
                    }
                }
            }
            if (yychar >= YYEOF)
            {
                yylvp--;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                yylpp--;
#endif
                yylexp--;
                yychar = YYEMPTY;
            }
            save->lexeme = (int) (yylvp - yylvals);
            yyps->save   = save;
        }
        if (yytable[yyn] == ctry)
        {
#if YYDEBUG
            if (yydebug)
                fprintf(stderr, "%s[%d]: state %d, shifting to state %d\n",
                                YYDEBUGSTR, yydepth, yystate, yyctable[ctry]);
#endif
            if (yychar < 0)
            {
                yylvp++;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                yylpp++;
#endif
                yylexp++;
            }
            if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM)
                goto yyoverflow;
            yystate = yyctable[ctry];
            *++yystack.s_mark = (YYINT) yystate;
            *++yystack.l_mark = yylval;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            *++yystack.p_mark = yylloc;
#endif
            yychar  = YYEMPTY;
            if (yyerrflag > 0) --yyerrflag;
            goto yyloop;
        }
        else
        {
            yyn = yyctable[ctry];
            goto yyreduce;
        }
    } /* End of code dealing with conflicts */
#endif /* YYBTYACC */
    if (((yyn = yysindex[yystate]) != 0) && (yyn += yychar) >= 0 &&
            yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yychar)
    {
#if YYDEBUG
        if (yydebug)
            fprintf(stderr, "%s[%d]: state %d, shifting to state %d\n",
                            YYDEBUGSTR, yydepth, yystate, yytable[yyn]);
#endif
        if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
        yystate = yytable[yyn];
        *++yystack.s_mark = yytable[yyn];
        *++yystack.l_mark = yylval;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        *++yystack.p_mark = yylloc;
#endif
        yychar = YYEMPTY;
        if (yyerrflag > 0)  --yyerrflag;
        goto yyloop;
    }
    if (((yyn = yyrindex[yystate]) != 0) && (yyn += yychar) >= 0 &&
            yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yychar)
    {
        yyn = yytable[yyn];
        goto yyreduce;
    }
    if (yyerrflag != 0) goto yyinrecovery;
#if YYBTYACC

    yynewerrflag = 1;
    goto yyerrhandler;
    goto yyerrlab; /* redundant goto avoids 'unused label' warning */

yyerrlab:
    /* explicit YYERROR from an action -- pop the rhs of the rule reduced
     * before looking for error recovery */
    yystack.s_mark -= yym;
    yystate = *yystack.s_mark;
    yystack.l_mark -= yym;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    yystack.p_mark -= yym;
#endif

    yynewerrflag = 0;
yyerrhandler:
    while (yyps->save)
    {
        int ctry;
        YYParseState *save = yyps->save;
#if YYDEBUG
        if (yydebug)
            fprintf(stderr, "%s[%d]: ERROR in state %d, CONFLICT BACKTRACKING to state %d, %d tokens\n",
                            YYDEBUGSTR, yydepth, yystate, yyps->save->state,
                    (int)(yylvp - yylvals - yyps->save->lexeme));
#endif
        /* Memorize most forward-looking error state in case it's really an error. */
        if (yyerrctx == NULL || yyerrctx->lexeme < yylvp - yylvals)
        {
            /* Free old saved error context state */
            if (yyerrctx) yyFreeState(yyerrctx);
            /* Create and fill out new saved error context state */
            yyerrctx                 = yyNewState((unsigned)(yystack.s_mark - yystack.s_base + 1));
            if (yyerrctx == NULL) goto yyenomem;
            yyerrctx->save           = yyps->save;
            yyerrctx->state          = yystate;
            yyerrctx->errflag        = yyerrflag;
            yyerrctx->yystack.s_mark = yyerrctx->yystack.s_base + (yystack.s_mark - yystack.s_base);
            memcpy (yyerrctx->yystack.s_base, yystack.s_base, (size_t) (yystack.s_mark - yystack.s_base + 1) * sizeof(YYINT));
            yyerrctx->yystack.l_mark = yyerrctx->yystack.l_base + (yystack.l_mark - yystack.l_base);
            memcpy (yyerrctx->yystack.l_base, yystack.l_base, (size_t) (yystack.l_mark - yystack.l_base + 1) * sizeof(YYSTYPE));
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            yyerrctx->yystack.p_mark = yyerrctx->yystack.p_base + (yystack.p_mark - yystack.p_base);
            memcpy (yyerrctx->yystack.p_base, yystack.p_base, (size_t) (yystack.p_mark - yystack.p_base + 1) * sizeof(YYLTYPE));
#endif
            yyerrctx->lexeme         = (int) (yylvp - yylvals);
        }
        yylvp          = yylvals   + save->lexeme;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        yylpp          = yylpsns   + save->lexeme;
#endif
        yylexp         = yylexemes + save->lexeme;
        yychar         = YYEMPTY;
        yystack.s_mark = yystack.s_base + (save->yystack.s_mark - save->yystack.s_base);
        memcpy (yystack.s_base, save->yystack.s_base, (size_t) (yystack.s_mark - yystack.s_base + 1) * sizeof(YYINT));
        yystack.l_mark = yystack.l_base + (save->yystack.l_mark - save->yystack.l_base);
        memcpy (yystack.l_base, save->yystack.l_base, (size_t) (yystack.l_mark - yystack.l_base + 1) * sizeof(YYSTYPE));
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        yystack.p_mark = yystack.p_base + (save->yystack.p_mark - save->yystack.p_base);
        memcpy (yystack.p_base, save->yystack.p_base, (size_t) (yystack.p_mark - yystack.p_base + 1) * sizeof(YYLTYPE));
#endif
        ctry           = ++save->ctry;
        yystate        = save->state;
        /* We tried shift, try reduce now */
        if ((yyn = yyctable[ctry]) >= 0) goto yyreduce;
        yyps->save     = save->save;
        save->save     = NULL;
        yyFreeState(save);

        /* Nothing left on the stack -- error */
        if (!yyps->save)
        {
#if YYDEBUG
            if (yydebug)
                fprintf(stderr, "%sdebug[%d,trial]: trial parse FAILED, entering ERROR mode\n",
                                YYPREFIX, yydepth);
#endif
            /* Restore state as it was in the most forward-advanced error */
            yylvp          = yylvals   + yyerrctx->lexeme;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            yylpp          = yylpsns   + yyerrctx->lexeme;
#endif
            yylexp         = yylexemes + yyerrctx->lexeme;
            yychar         = yylexp[-1];
            yylval         = yylvp[-1];
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            yylloc         = yylpp[-1];
#endif
            yystack.s_mark = yystack.s_base + (yyerrctx->yystack.s_mark - yyerrctx->yystack.s_base);
            memcpy (yystack.s_base, yyerrctx->yystack.s_base, (size_t) (yystack.s_mark - yystack.s_base + 1) * sizeof(YYINT));
            yystack.l_mark = yystack.l_base + (yyerrctx->yystack.l_mark - yyerrctx->yystack.l_base);
            memcpy (yystack.l_base, yyerrctx->yystack.l_base, (size_t) (yystack.l_mark - yystack.l_base + 1) * sizeof(YYSTYPE));
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            yystack.p_mark = yystack.p_base + (yyerrctx->yystack.p_mark - yyerrctx->yystack.p_base);
            memcpy (yystack.p_base, yyerrctx->yystack.p_base, (size_t) (yystack.p_mark - yystack.p_base + 1) * sizeof(YYLTYPE));
#endif
            yystate        = yyerrctx->state;
            yyFreeState(yyerrctx);
            yyerrctx       = NULL;
        }
        yynewerrflag = 1;
    }
    if (yynewerrflag == 0) goto yyinrecovery;
#endif /* YYBTYACC */

    YYERROR_CALL("syntax error");
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    yyerror_loc_range[1] = yylloc; /* lookahead position is error start position */
#endif

#if !YYBTYACC
    goto yyerrlab; /* redundant goto avoids 'unused label' warning */
yyerrlab:
#endif
    ++yynerrs;

yyinrecovery:
    if (yyerrflag < 3)
    {
        yyerrflag = 3;
        for (;;)
        {
            if (((yyn = yysindex[*yystack.s_mark]) != 0) && (yyn += YYERRCODE) >= 0 &&
                    yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) YYERRCODE)
            {
#if YYDEBUG
                if (yydebug)
                    fprintf(stderr, "%s[%d]: state %d, error recovery shifting to state %d\n",
                                    YYDEBUGSTR, yydepth, *yystack.s_mark, yytable[yyn]);
#endif
                if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
                yystate = yytable[yyn];
                *++yystack.s_mark = yytable[yyn];
                *++yystack.l_mark = yylval;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                /* lookahead position is error end position */
                yyerror_loc_range[2] = yylloc;
                YYLLOC_DEFAULT(yyloc, yyerror_loc_range, 2); /* position of error span */
                *++yystack.p_mark = yyloc;
#endif
                goto yyloop;
            }
            else
            {
#if YYDEBUG
                if (yydebug)
                    fprintf(stderr, "%s[%d]: error recovery discarding state %d\n",
                                    YYDEBUGSTR, yydepth, *yystack.s_mark);
#endif
                if (yystack.s_mark <= yystack.s_base) goto yyabort;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                /* the current TOS position is the error start position */
                yyerror_loc_range[1] = *yystack.p_mark;
#endif
#if defined(YYDESTRUCT_CALL)
#if YYBTYACC
                if (!yytrial)
#endif /* YYBTYACC */
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                    YYDESTRUCT_CALL("error: discarding state",
                                    yystos[*yystack.s_mark], yystack.l_mark, yystack.p_mark);
#else
                    YYDESTRUCT_CALL("error: discarding state",
                                    yystos[*yystack.s_mark], yystack.l_mark);
#endif /* defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED) */
#endif /* defined(YYDESTRUCT_CALL) */
                --yystack.s_mark;
                --yystack.l_mark;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                --yystack.p_mark;
#endif
            }
        }
    }
    else
    {
        if (yychar == YYEOF) goto yyabort;
#if YYDEBUG
        if (yydebug)
        {
            if ((yys = yyname[YYTRANSLATE(yychar)]) == NULL) yys = yyname[YYUNDFTOKEN];
            fprintf(stderr, "%s[%d]: state %d, error recovery discarding token %d (%s)\n",
                            YYDEBUGSTR, yydepth, yystate, yychar, yys);
        }
#endif
#if defined(YYDESTRUCT_CALL)
#if YYBTYACC
        if (!yytrial)
#endif /* YYBTYACC */
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
            YYDESTRUCT_CALL("error: discarding token", yychar, &yylval, &yylloc);
#else
            YYDESTRUCT_CALL("error: discarding token", yychar, &yylval);
#endif /* defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED) */
#endif /* defined(YYDESTRUCT_CALL) */
        yychar = YYEMPTY;
        goto yyloop;
    }

yyreduce:
    yym = yylen[yyn];
#if YYDEBUG
    if (yydebug)
    {
        fprintf(stderr, "%s[%d]: state %d, reducing by rule %d (%s)",
                        YYDEBUGSTR, yydepth, yystate, yyn, yyrule[yyn]);
#ifdef YYSTYPE_TOSTRING
#if YYBTYACC
        if (!yytrial)
#endif /* YYBTYACC */
            if (yym > 0)
            {
                int i;
                fputc('<', stderr);
                for (i = yym; i > 0; i--)
                {
                    if (i != yym) fputs(", ", stderr);
                    fputs(YYSTYPE_TOSTRING(yystos[yystack.s_mark[1-i]],
                                           yystack.l_mark[1-i]), stderr);
                }
                fputc('>', stderr);
            }
#endif
        fputc('\n', stderr);
    }
#endif
    if (yym > 0)
        yyval = yystack.l_mark[1-yym];
    else
        memset(&yyval, 0, sizeof yyval);
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)

    /* Perform position reduction */
    memset(&yyloc, 0, sizeof(yyloc));
#if YYBTYACC
    if (!yytrial)
#endif /* YYBTYACC */
    {
        YYLLOC_DEFAULT(yyloc, &yystack.p_mark[-yym], yym);
        /* just in case YYERROR is invoked within the action, save
           the start of the rhs as the error start position */
        yyerror_loc_range[1] = yystack.p_mark[1-yym];
    }
#endif

    switch (yyn)
    {
case 5:
#line 166 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_wcs(yystack.l_mark[0].wc);
		}
#line 1738 "parser.c"
break;
case 6:
#line 170 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_wcs(yystack.l_mark[0].wc);
		}
#line 1745 "parser.c"
break;
case 9:
#line 181 "../../upstream/adv_cmds/localedef/parser.y"
	{
			com_char = yystack.l_mark[-1].wc;
		}
#line 1752 "parser.c"
break;
case 10:
#line 185 "../../upstream/adv_cmds/localedef/parser.y"
	{
			esc_char = yystack.l_mark[-1].wc;
		}
#line 1759 "parser.c"
break;
case 11:
#line 189 "../../upstream/adv_cmds/localedef/parser.y"
	{
			mb_cur_max = yystack.l_mark[-1].num;
		}
#line 1766 "parser.c"
break;
case 12:
#line 193 "../../upstream/adv_cmds/localedef/parser.y"
	{
			mb_cur_min = yystack.l_mark[-1].num;
		}
#line 1773 "parser.c"
break;
case 13:
#line 197 "../../upstream/adv_cmds/localedef/parser.y"
	{
			wchar_t *w = get_wcs();
			set_wide_encoding(to_mb_string(w));
			free(w);
		}
#line 1782 "parser.c"
break;
case 14:
#line 203 "../../upstream/adv_cmds/localedef/parser.y"
	{
			set_wide_encoding(yystack.l_mark[-1].token);
		}
#line 1789 "parser.c"
break;
case 15:
#line 209 "../../upstream/adv_cmds/localedef/parser.y"
	{
			copy_category(yystack.l_mark[-1].token);
		}
#line 1796 "parser.c"
break;
case 16:
#line 213 "../../upstream/adv_cmds/localedef/parser.y"
	{
			wchar_t *w = get_wcs();
			copy_category(to_mb_string(w));
			free(w);
		}
#line 1805 "parser.c"
break;
case 17:
#line 219 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			/*
			 * This entire branch of grammar is actually __APPLE__,
			 * but no preproc before bison.
			 */

			/* The C locale could be mistaken as a char. */
			wchar_t w[2];

			w[0] = yystack.l_mark[-1].wc;
			w[1] = '\0';

			copy_category(w);
#endif
		}
#line 1825 "parser.c"
break;
case 31:
#line 263 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap(yystack.l_mark[-1].token, yystack.l_mark[0].wc);
			scan_to_eol();
		}
#line 1833 "parser.c"
break;
case 32:
#line 268 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_range(yystack.l_mark[-3].token, yystack.l_mark[-1].token, yystack.l_mark[0].wc);
			scan_to_eol();
		}
#line 1841 "parser.c"
break;
case 36:
#line 280 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_width(yystack.l_mark[-2].wc, yystack.l_mark[-1].num);
		}
#line 1848 "parser.c"
break;
case 37:
#line 284 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_undefined(yystack.l_mark[-2].token);
		}
#line 1855 "parser.c"
break;
case 38:
#line 288 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_width_range(yystack.l_mark[-4].wc, yystack.l_mark[-2].wc, yystack.l_mark[-1].num);
		}
#line 1862 "parser.c"
break;
case 39:
#line 292 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_undefined(yystack.l_mark[-4].token);
			add_charmap_undefined(yystack.l_mark[-2].token);
		}
#line 1870 "parser.c"
break;
case 40:
#line 297 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_width(yystack.l_mark[-4].wc, yystack.l_mark[-1].num);
			add_charmap_undefined(yystack.l_mark[-2].token);
		}
#line 1878 "parser.c"
break;
case 41:
#line 302 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_width(yystack.l_mark[-2].wc, yystack.l_mark[-1].num);
			add_charmap_undefined(yystack.l_mark[-4].token);
		}
#line 1886 "parser.c"
break;
case 43:
#line 310 "../../upstream/adv_cmds/localedef/parser.y"
	{
			dump_ctype();
		}
#line 1893 "parser.c"
break;
case 69:
#line 347 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_ctype_range(yystack.l_mark[0].wc);
		}
#line 1900 "parser.c"
break;
case 70:
#line 353 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_ctype(yystack.l_mark[0].wc);
		}
#line 1907 "parser.c"
break;
case 71:
#line 357 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_undefined(yystack.l_mark[0].token);
		}
#line 1914 "parser.c"
break;
case 74:
#line 368 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_caseconv(yystack.l_mark[-3].wc, yystack.l_mark[-1].wc);
		}
#line 1921 "parser.c"
break;
case 75:
#line 372 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_undefined(yystack.l_mark[-3].token);
		}
#line 1928 "parser.c"
break;
case 76:
#line 376 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_undefined(yystack.l_mark[-3].token);
			add_charmap_undefined(yystack.l_mark[-1].token);
		}
#line 1936 "parser.c"
break;
case 77:
#line 381 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_charmap_undefined(yystack.l_mark[-1].token);
		}
#line 1943 "parser.c"
break;
case 78:
#line 387 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			dump_collate();
#endif
		}
#line 1952 "parser.c"
break;
case 80:
#line 413 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			dump_collate();
#endif
		}
#line 1961 "parser.c"
break;
case 87:
#line 432 "../../upstream/adv_cmds/localedef/parser.y"
	{
			define_collsym(yystack.l_mark[-1].token);
		}
#line 1968 "parser.c"
break;
case 88:
#line 439 "../../upstream/adv_cmds/localedef/parser.y"
	{
			define_collelem(yystack.l_mark[-3].token, get_wcs());
		}
#line 1975 "parser.c"
break;
case 89:
#line 445 "../../upstream/adv_cmds/localedef/parser.y"
	{
			/* If no order list supplied default to one forward */
			add_order_bit(T_FORWARD);
			add_order_directive();
		}
#line 1984 "parser.c"
break;
case 91:
#line 455 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_directive();
		}
#line 1991 "parser.c"
break;
case 92:
#line 459 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_directive();
		}
#line 1998 "parser.c"
break;
case 95:
#line 469 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_bit(T_FORWARD);
		}
#line 2005 "parser.c"
break;
case 96:
#line 473 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_bit(T_BACKWARD);
		}
#line 2012 "parser.c"
break;
case 97:
#line 477 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_bit(T_POSITION);
		}
#line 2019 "parser.c"
break;
case 100:
#line 487 "../../upstream/adv_cmds/localedef/parser.y"
	{
			end_order_collsym(yystack.l_mark[-1].collsym);
		}
#line 2026 "parser.c"
break;
case 101:
#line 491 "../../upstream/adv_cmds/localedef/parser.y"
	{
			end_order();
		}
#line 2033 "parser.c"
break;
case 102:
#line 495 "../../upstream/adv_cmds/localedef/parser.y"
	{
			end_order();
		}
#line 2040 "parser.c"
break;
case 103:
#line 501 "../../upstream/adv_cmds/localedef/parser.y"
	{
			start_order_char(yystack.l_mark[0].wc);
		}
#line 2047 "parser.c"
break;
case 104:
#line 505 "../../upstream/adv_cmds/localedef/parser.y"
	{
			start_order_ellipsis();
		}
#line 2054 "parser.c"
break;
case 105:
#line 509 "../../upstream/adv_cmds/localedef/parser.y"
	{
			start_order_collelem(yystack.l_mark[0].collelem);
		}
#line 2061 "parser.c"
break;
case 106:
#line 513 "../../upstream/adv_cmds/localedef/parser.y"
	{
			start_order_undefined();
		}
#line 2068 "parser.c"
break;
case 107:
#line 517 "../../upstream/adv_cmds/localedef/parser.y"
	{
			start_order_symbol(yystack.l_mark[0].token);
		}
#line 2075 "parser.c"
break;
case 111:
#line 528 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_collelem(yystack.l_mark[0].collelem);
		}
#line 2082 "parser.c"
break;
case 112:
#line 532 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_collsym(yystack.l_mark[0].collsym);
		}
#line 2089 "parser.c"
break;
case 113:
#line 536 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_char(yystack.l_mark[0].wc);
		}
#line 2096 "parser.c"
break;
case 114:
#line 540 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_ellipsis();
		}
#line 2103 "parser.c"
break;
case 115:
#line 544 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_ignore();
		}
#line 2110 "parser.c"
break;
case 116:
#line 548 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_symbol(yystack.l_mark[0].token);
		}
#line 2117 "parser.c"
break;
case 117:
#line 552 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_order_subst();
		}
#line 2124 "parser.c"
break;
case 120:
#line 562 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_subst_char(yystack.l_mark[0].wc);
		}
#line 2131 "parser.c"
break;
case 121:
#line 566 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_subst_collsym(yystack.l_mark[0].collsym);
		}
#line 2138 "parser.c"
break;
case 122:
#line 570 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_subst_collelem(yystack.l_mark[0].collelem);
		}
#line 2145 "parser.c"
break;
case 123:
#line 574 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_subst_symbol(yystack.l_mark[0].token);
		}
#line 2152 "parser.c"
break;
case 124:
#line 580 "../../upstream/adv_cmds/localedef/parser.y"
	{
			dump_messages();
		}
#line 2159 "parser.c"
break;
case 126:
#line 585 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			dump_messages();
#endif
		}
#line 2168 "parser.c"
break;
case 133:
#line 603 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_message(get_wcs());
		}
#line 2175 "parser.c"
break;
case 134:
#line 609 "../../upstream/adv_cmds/localedef/parser.y"
	{
			dump_monetary();
		}
#line 2182 "parser.c"
break;
case 136:
#line 614 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			dump_monetary();
#endif
		}
#line 2191 "parser.c"
break;
case 159:
#line 650 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_monetary_str(get_wcs());
		}
#line 2198 "parser.c"
break;
case 160:
#line 654 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_monetary_num(yystack.l_mark[-1].num);
		}
#line 2205 "parser.c"
break;
case 162:
#line 659 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			reset_monetary_group();
#endif
		}
#line 2214 "parser.c"
break;
case 163:
#line 667 "../../upstream/adv_cmds/localedef/parser.y"
	{
			reset_monetary_group();
			add_monetary_group(yystack.l_mark[0].num);
		}
#line 2222 "parser.c"
break;
case 164:
#line 672 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_monetary_group(yystack.l_mark[0].num);
		}
#line 2229 "parser.c"
break;
case 165:
#line 679 "../../upstream/adv_cmds/localedef/parser.y"
	{
			dump_numeric();
		}
#line 2236 "parser.c"
break;
case 167:
#line 684 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			dump_numeric();
#endif
		}
#line 2245 "parser.c"
break;
case 170:
#line 698 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_numeric_str(get_wcs());
		}
#line 2252 "parser.c"
break;
case 174:
#line 710 "../../upstream/adv_cmds/localedef/parser.y"
	{
			reset_numeric_group();
			add_numeric_group(yystack.l_mark[0].num);
		}
#line 2260 "parser.c"
break;
case 175:
#line 715 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_numeric_group(yystack.l_mark[0].num);
		}
#line 2267 "parser.c"
break;
case 176:
#line 722 "../../upstream/adv_cmds/localedef/parser.y"
	{
			dump_time();
		}
#line 2274 "parser.c"
break;
case 178:
#line 727 "../../upstream/adv_cmds/localedef/parser.y"
	{
#ifdef __APPLE__
			dump_time();
#endif
		}
#line 2283 "parser.c"
break;
case 181:
#line 739 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_time_str(get_wcs());
		}
#line 2290 "parser.c"
break;
case 182:
#line 743 "../../upstream/adv_cmds/localedef/parser.y"
	{
			check_time_list();
		}
#line 2297 "parser.c"
break;
case 198:
#line 768 "../../upstream/adv_cmds/localedef/parser.y"
	{
			add_time_list(get_wcs());
		}
#line 2304 "parser.c"
break;
case 199:
#line 772 "../../upstream/adv_cmds/localedef/parser.y"
	{
			reset_time_list();
			add_time_list(get_wcs());
		}
#line 2312 "parser.c"
break;
#line 2314 "parser.c"
    default:
        break;
    }
    yystack.s_mark -= yym;
    yystate = *yystack.s_mark;
    yystack.l_mark -= yym;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    yystack.p_mark -= yym;
#endif
    yym = yylhs[yyn];
    if (yystate == 0 && yym == 0)
    {
#if YYDEBUG
        if (yydebug)
        {
            fprintf(stderr, "%s[%d]: after reduction, ", YYDEBUGSTR, yydepth);
#ifdef YYSTYPE_TOSTRING
#if YYBTYACC
            if (!yytrial)
#endif /* YYBTYACC */
                fprintf(stderr, "result is <%s>, ", YYSTYPE_TOSTRING(yystos[YYFINAL], yyval));
#endif
            fprintf(stderr, "shifting from state 0 to final state %d\n", YYFINAL);
        }
#endif
        yystate = YYFINAL;
        *++yystack.s_mark = YYFINAL;
        *++yystack.l_mark = yyval;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        *++yystack.p_mark = yyloc;
#endif
        if (yychar < 0)
        {
#if YYBTYACC
            do {
            if (yylvp < yylve)
            {
                /* we're currently re-reading tokens */
                yylval = *yylvp++;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                yylloc = *yylpp++;
#endif
                yychar = *yylexp++;
                break;
            }
            if (yyps->save)
            {
                /* in trial mode; save scanner results for future parse attempts */
                if (yylvp == yylvlim)
                {   /* Enlarge lexical value queue */
                    size_t p = (size_t) (yylvp - yylvals);
                    size_t s = (size_t) (yylvlim - yylvals);

                    s += YYLVQUEUEGROWTH;
                    if ((yylexemes = (YYINT *)realloc(yylexemes, s * sizeof(YYINT))) == NULL)
                        goto yyenomem;
                    if ((yylvals   = (YYSTYPE *)realloc(yylvals, s * sizeof(YYSTYPE))) == NULL)
                        goto yyenomem;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                    if ((yylpsns   = (YYLTYPE *)realloc(yylpsns, s * sizeof(YYLTYPE))) == NULL)
                        goto yyenomem;
#endif
                    yylvp   = yylve = yylvals + p;
                    yylvlim = yylvals + s;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                    yylpp   = yylpe = yylpsns + p;
                    yylplim = yylpsns + s;
#endif
                    yylexp  = yylexemes + p;
                }
                *yylexp = (YYINT) YYLEX;
                *yylvp++ = yylval;
                yylve++;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
                *yylpp++ = yylloc;
                yylpe++;
#endif
                yychar = *yylexp++;
                break;
            }
            /* normal operation, no conflict encountered */
#endif /* YYBTYACC */
            yychar = YYLEX;
#if YYBTYACC
            } while (0);
#endif /* YYBTYACC */
            if (yychar < 0) yychar = YYEOF;
#if YYDEBUG
            if (yydebug)
            {
                if ((yys = yyname[YYTRANSLATE(yychar)]) == NULL) yys = yyname[YYUNDFTOKEN];
                fprintf(stderr, "%s[%d]: state %d, reading token %d (%s)\n",
                                YYDEBUGSTR, yydepth, YYFINAL, yychar, yys);
            }
#endif
        }
        if (yychar == YYEOF) goto yyaccept;
        goto yyloop;
    }
    if (((yyn = yygindex[yym]) != 0) && (yyn += yystate) >= 0 &&
            yyn <= YYTABLESIZE && yycheck[yyn] == (YYINT) yystate)
        yystate = yytable[yyn];
    else
        yystate = yydgoto[yym];
#if YYDEBUG
    if (yydebug)
    {
        fprintf(stderr, "%s[%d]: after reduction, ", YYDEBUGSTR, yydepth);
#ifdef YYSTYPE_TOSTRING
#if YYBTYACC
        if (!yytrial)
#endif /* YYBTYACC */
            fprintf(stderr, "result is <%s>, ", YYSTYPE_TOSTRING(yystos[yystate], yyval));
#endif
        fprintf(stderr, "shifting from state %d to state %d\n", *yystack.s_mark, yystate);
    }
#endif
    if (yystack.s_mark >= yystack.s_last && yygrowstack(&yystack) == YYENOMEM) goto yyoverflow;
    *++yystack.s_mark = (YYINT) yystate;
    *++yystack.l_mark = yyval;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    *++yystack.p_mark = yyloc;
#endif
    goto yyloop;
#if YYBTYACC

    /* Reduction declares that this path is valid. Set yypath and do a full parse */
yyvalid:
    if (yypath) YYABORT;
    while (yyps->save)
    {
        YYParseState *save = yyps->save;
        yyps->save = save->save;
        save->save = yypath;
        yypath = save;
    }
#if YYDEBUG
    if (yydebug)
        fprintf(stderr, "%s[%d]: state %d, CONFLICT trial successful, backtracking to state %d, %d tokens\n",
                        YYDEBUGSTR, yydepth, yystate, yypath->state, (int)(yylvp - yylvals - yypath->lexeme));
#endif
    if (yyerrctx)
    {
        yyFreeState(yyerrctx);
        yyerrctx = NULL;
    }
    yylvp          = yylvals + yypath->lexeme;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    yylpp          = yylpsns + yypath->lexeme;
#endif
    yylexp         = yylexemes + yypath->lexeme;
    yychar         = YYEMPTY;
    yystack.s_mark = yystack.s_base + (yypath->yystack.s_mark - yypath->yystack.s_base);
    memcpy (yystack.s_base, yypath->yystack.s_base, (size_t) (yystack.s_mark - yystack.s_base + 1) * sizeof(YYINT));
    yystack.l_mark = yystack.l_base + (yypath->yystack.l_mark - yypath->yystack.l_base);
    memcpy (yystack.l_base, yypath->yystack.l_base, (size_t) (yystack.l_mark - yystack.l_base + 1) * sizeof(YYSTYPE));
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
    yystack.p_mark = yystack.p_base + (yypath->yystack.p_mark - yypath->yystack.p_base);
    memcpy (yystack.p_base, yypath->yystack.p_base, (size_t) (yystack.p_mark - yystack.p_base + 1) * sizeof(YYLTYPE));
#endif
    yystate        = yypath->state;
    goto yyloop;
#endif /* YYBTYACC */

yyoverflow:
    YYERROR_CALL("yacc stack overflow");
#if YYBTYACC
    goto yyabort_nomem;
yyenomem:
    YYERROR_CALL("memory exhausted");
yyabort_nomem:
#endif /* YYBTYACC */
    yyresult = 2;
    goto yyreturn;

yyabort:
    yyresult = 1;
    goto yyreturn;

yyaccept:
#if YYBTYACC
    if (yyps->save) goto yyvalid;
#endif /* YYBTYACC */
    yyresult = 0;

yyreturn:
#if defined(YYDESTRUCT_CALL)
    if (yychar != YYEOF && yychar != YYEMPTY)
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        YYDESTRUCT_CALL("cleanup: discarding token", yychar, &yylval, &yylloc);
#else
        YYDESTRUCT_CALL("cleanup: discarding token", yychar, &yylval);
#endif /* defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED) */

    {
        YYSTYPE *pv;
#if defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED)
        YYLTYPE *pp;

        for (pv = yystack.l_base, pp = yystack.p_base; pv <= yystack.l_mark; ++pv, ++pp)
             YYDESTRUCT_CALL("cleanup: discarding state",
                             yystos[*(yystack.s_base + (pv - yystack.l_base))], pv, pp);
#else
        for (pv = yystack.l_base; pv <= yystack.l_mark; ++pv)
             YYDESTRUCT_CALL("cleanup: discarding state",
                             yystos[*(yystack.s_base + (pv - yystack.l_base))], pv);
#endif /* defined(YYLTYPE) || defined(YYLTYPE_IS_DECLARED) */
    }
#endif /* defined(YYDESTRUCT_CALL) */

#if YYBTYACC
    if (yyerrctx)
    {
        yyFreeState(yyerrctx);
        yyerrctx = NULL;
    }
    while (yyps)
    {
        YYParseState *save = yyps;
        yyps = save->save;
        save->save = NULL;
        yyFreeState(save);
    }
    while (yypath)
    {
        YYParseState *save = yypath;
        yypath = save->save;
        save->save = NULL;
        yyFreeState(save);
    }
#endif /* YYBTYACC */
    yyfreestack(&yystack);
    return (yyresult);
}
