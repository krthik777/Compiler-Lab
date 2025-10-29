%{
#include "y.tab.h"
#include <stdio.h>
#include <string.h>

extern int yylval;
%}

%%

[0-9]+                      {yylval = atoi(yytext); return NUMBER;}

"+"                         {return '+';}
"-"                         {return '-';}
"*"                         {return '*';}
"/"                         {return '/';}
"("                         {return '(';}
")"                         {return ')';}

[ \t]+                      {}
\n                          {return 0;}

%%

int yywrap(){
    return 1;
}