/* lexer.l */
%{
#include <stdio.h>
#include <string.h>
#include "parser.tab.h"
void yyerror(const char *s);
%}
%option noyywrap
%option yylineno
%%
"int"           { yylval.sval = strdup(yytext); return TYPE; }
"float"         { yylval.sval = strdup(yytext); return TYPE; }
"void"          { yylval.sval = strdup(yytext); return TYPE; }
"char"          { yylval.sval = strdup(yytext); return TYPE; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"return"        { return RETURN; }
"printf"        { return PRINT; }
"scanf"         { return SCANF; }
"struct"        { return STRUCT; }
[0-9]+          { yylval.sval = strdup(yytext); return NUM; }
[0-9]+\.[0-9]+  { yylval.sval = strdup(yytext); return NUM; }
[a-zA-Z_][a-zA-Z0-9_]* {
    yylval.sval = strdup(yytext);
    return ID;
}
\"([^\\\"]|\\.)*\" {
    yylval.sval = strdup(yytext);
    return STRING_LITERAL;
}
"=="    { return EQ; }
"!="    { return NEQ; }
"<="    { return LE; }
">="    { return GE; }
"<"     { return LT; }
">"     { return GT; }
"+"     { return PLUS; }
"-"     { return MINUS; }
"*"     { return MUL; }
"/"     { return DIV; }
"="     { return ASSIGN; }
"("     { return LPAREN; }
")"     { return RPAREN; }
"{"     { return LBRACE; }
"}"     { return RBRACE; }
"["     { return LBRACKET; }
"]"     { return RBRACKET; }
";"     { return SEMICOLON; }
","     { return COMMA; }
"."     { return DOT; }
"&"     { /* игнорируем & чтобы scanf(&x) стало scanf(x) */ }
"//".*  { /* однострочный комментарий */ }
"/*"([^*]|\*+[^*/])*\*+"/"  { /* многострочный комментарий */ }
"#".*   { /* препроцессор */ }
[ \t\r\n]+ { /* пробелы */ }
.       { /* неизвестные символы игнорируем */ }
%%