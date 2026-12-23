#ifndef _yy_defines_h_
#define _yy_defines_h_

#define ANALYTICS 257
#define APPLICATION 258
#define DEFAULT 259
#define NOARGS 260
#define PATH 261
#define ADDARG 262
#define CWDPATH 263
#define FLAG 264
#define ARG 265
#define OPTARG 266
#define ENV 267
#define ARGMODE 268
#define LOGONLY 269
#define PATTERN 270
#define ID 271
#ifdef YYSTYPE
#undef  YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
#endif
#ifndef YYSTYPE_IS_DECLARED
#define YYSTYPE_IS_DECLARED 1
typedef union YYSTYPE {
	char	*str;
	int	 num;
	unsigned int	flag;
} YYSTYPE;
#endif /* !YYSTYPE_IS_DECLARED */
extern YYSTYPE yylval;

#endif /* _yy_defines_h_ */
