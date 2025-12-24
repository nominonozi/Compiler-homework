%{
#include <cool-parse.h>
#include <stringtab.h>
#include <utilities.h>

#define yylval cool_yylval
#define yylex  cool_yylex

#define MAX_STR_CONST 1025
#define YY_NO_UNPUT

extern int curr_lineno;
extern YYSTYPE cool_yylval;
extern FILE *fin;

#undef YY_INPUT
#define YY_INPUT(buf,result,max_size) \
	if ( (result = fread( (char*)buf, sizeof(char), max_size, fin)) < 0) \
		YY_FATAL_ERROR( "read() in flex scanner failed");

char string_buf[MAX_STR_CONST];
char *string_buf_ptr;

extern int curr_lineno;
extern int verbose_flag;

extern YYSTYPE cool_yylval;

%}

%option noyywrap

%x COMMENT
%x STRING

DARROW          =>
ASSIGN          <-
LE              <=
DIGIT           [0-9]
LOWER           [a-z]
UPPER           [A-Z]
LETTER          [a-zA-Z]
ALNUM           [a-zA-Z0-9_]

%%

%{
static int comment_level;
%}

 /* 注释处理 */
"(*"            { 
    fprintf(stderr, "DEBUG: Starting multi-line comment at line %d\n", curr_lineno);
    BEGIN(COMMENT); 
    comment_level = 1; 
}
<COMMENT>"(*"   { 
    comment_level++; 
    fprintf(stderr, "DEBUG: Nested comment, depth now %d at line %d\n", comment_level, curr_lineno);
}
<COMMENT>"*)"   { 
    comment_level--; 
    fprintf(stderr, "DEBUG: Closing comment, depth now %d at line %d\n", comment_level, curr_lineno);
    if (comment_level == 0) BEGIN(INITIAL);
}
<COMMENT><<EOF>> { 
    BEGIN(INITIAL); 
    fprintf(stderr, "DEBUG: ERROR - EOF in comment at line %d\n", curr_lineno);
    cool_yylval.error_msg = "EOF in comment";
    return ERROR; 
}
<COMMENT>\n     { curr_lineno++; }
<COMMENT>.      { }

 /* 多字符操作符 */
{DARROW}        { return DARROW; }
{ASSIGN}        { return ASSIGN; }
{LE}            { return LE; }

 /* 单字符操作符 */
"+"             { return '+'; }
"-"             { return '-'; }
"*"             { return '*'; }
"/"             { return '/'; }
"<"             { return '<'; }
"="             { return '='; }
"."             { return '.'; }
"@"             { return '@'; }
","             { return ','; }
";"             { return ';'; }
"("             { return '('; }
")"             { return ')'; }
"{"             { return '{'; }
"}"             { return '}'; }
":"             { return ':'; }
"~"             { return '~'; }

 /* 关键字 - 使用明确的模式避免冲突 */
[cC][lL][aA][sS][sS]          { return CLASS; }
[iI][fF]                      { return IF; }
[tT][hH][eE][nN]              { return THEN; }
[eE][lL][sS][eE]              { return ELSE; }
[fF][iI]                      { return FI; }
[iI][nN]                      { return IN; }
[iI][nN][hH][eE][rR][iI][tT][sS]  { return INHERITS; }
[iI][sS][vV][oO][iI][dD]      { return ISVOID; }
[lL][eE][tT]                  { return LET; }
[lL][oO][oO][pP]              { return LOOP; }
[pP][oO][oO][lL]              { return POOL; }
[wW][hH][iI][lL][eE]          { return WHILE; }
[cC][aA][sS][eE]              { return CASE; }
[eE][sS][aA][cC]              { return ESAC; }
[nN][eE][wW]                  { return NEW; }
[oO][fF]                      { return OF; }
[nN][oO][tT]                  { return NOT; }

 /* 布尔常量 */
t[rR][uU][eE]                 { cool_yylval.boolean = 1; return BOOL_CONST; }
f[aA][lL][sS][eE]             { cool_yylval.boolean = 0; return BOOL_CONST; }

 /* 标识符 */
[a-z][a-zA-Z0-9_]*            { 
    cool_yylval.symbol = stringtable.add_string(yytext); 
    return OBJECTID; 
}
[A-Z][a-zA-Z0-9_]*            { 
    cool_yylval.symbol = stringtable.add_string(yytext); 
    return TYPEID; 
}

 /* 整数常量 */
[0-9]+                        { 
    cool_yylval.symbol = stringtable.add_string(yytext); 
    return INT_CONST; 
}

 /* 空白字符 */
[ \f\r\t\v]+                  { }
\n                            { curr_lineno++; }

 /* 字符串处理 */
\"                            { 
    fprintf(stderr, "DEBUG: Starting string at line %d\n", curr_lineno);
    BEGIN(STRING); 
    string_buf_ptr = string_buf; 
}
<STRING>\"                    { 
    BEGIN(INITIAL); 
    *string_buf_ptr = '\0';
    fprintf(stderr, "DEBUG: Ending string, content: '%s' at line %d\n", string_buf, curr_lineno);
    if (string_buf_ptr - string_buf >= MAX_STR_CONST) {
        cool_yylval.error_msg = "String constant too long";
        return ERROR;
    }
    cool_yylval.symbol = stringtable.add_string(string_buf);
    return STR_CONST;
}
<STRING>\n                    { 
    BEGIN(INITIAL); 
    fprintf(stderr, "DEBUG: ERROR - Unterminated string constant at line %d\n", curr_lineno);
    cool_yylval.error_msg = "Unterminated string constant";
    return ERROR;
}
<STRING><<EOF>>               { 
    BEGIN(INITIAL); 
    fprintf(stderr, "DEBUG: ERROR - EOF in string constant at line %d\n", curr_lineno);
    cool_yylval.error_msg = "EOF in string constant";
    return ERROR;
}
<STRING>\\n                   { 
    fprintf(stderr, "DEBUG: Found escaped newline in string at line %d\n", curr_lineno);
    *string_buf_ptr++ = '\n'; 
}
<STRING>\\t                   { 
    fprintf(stderr, "DEBUG: Found escaped tab in string at line %d\n", curr_lineno);
    *string_buf_ptr++ = '\t'; 
}
<STRING>\\b                   { *string_buf_ptr++ = '\b'; }
<STRING>\\f                   { *string_buf_ptr++ = '\f'; }
<STRING>\\\n                  { 
    fprintf(stderr, "DEBUG: Found escaped newline with line increment at line %d\n", curr_lineno);
    *string_buf_ptr++ = '\n'; 
    curr_lineno++; 
}
<STRING>\\.                   { 
    fprintf(stderr, "DEBUG: Found escaped character '%c' in string at line %d\n", yytext[1], curr_lineno);
    *string_buf_ptr++ = yytext[1]; 
}
<STRING>.                     { 
    if (string_buf_ptr - string_buf >= MAX_STR_CONST - 1) {
        fprintf(stderr, "DEBUG: ERROR - String too long at line %d\n", curr_lineno);
        cool_yylval.error_msg = "String constant too long";
        BEGIN(INITIAL);
        return ERROR;
    }
    if (yytext[0] == '\0') {
        fprintf(stderr, "DEBUG: ERROR - String contains null character at line %d\n", curr_lineno);
        cool_yylval.error_msg = "String contains null character";
        BEGIN(INITIAL);
        return ERROR;
    }
    fprintf(stderr, "DEBUG: Adding character '%c' to string at line %d\n", yytext[0], curr_lineno);
    *string_buf_ptr++ = yytext[0];
}

 /* 单行注释 */
--[^\n]*                      { 
    fprintf(stderr, "DEBUG: Found single-line comment at line %d\n", curr_lineno);
}

 /* 未匹配的 *) */
"*)"                          { 
    fprintf(stderr, "DEBUG: ERROR - Unmatched *) at line %d\n", curr_lineno);
    cool_yylval.error_msg = "Unmatched *)";
    return ERROR;
}

 /* 错误处理 */
.                             { 
    fprintf(stderr, "DEBUG: ERROR - Invalid character '%s' at line %d\n", yytext, curr_lineno);
    cool_yylval.error_msg = yytext; 
    return ERROR; 
}

%%
