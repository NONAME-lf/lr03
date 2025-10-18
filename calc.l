%{
#include "src/ast.h"
#include "calc.tab.h"
#include <stdlib.h>
#include <string.h>
%}

DIGIT  [0-9]
ID     [a-zA-Z_][a-zA-Z0-9_]*

%%
[ \t\r]+        ;
"//".*\n           ;
{DIGIT}+            { yylval.intval = atoi(yytext); return NUMBER; }
{ID}                { yylval.id = strdup(yytext); return IDENT; }
"+"                return PLUS;
"-"                return MINUS;
"*"                return MUL;
"/"                return DIV;
"("                return LPAREN;
")"                return RPAREN;
";"                return SEMI;
"="                return ASSIGN;
.                   return yytext[0];
%%

int yywrap(void) { return 1; }
