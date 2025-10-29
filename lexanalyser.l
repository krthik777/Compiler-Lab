%{
#include <stdio.h>
#include <stdlib.h>
%}

%%
[0-9]+                       {printf("%s :is a number \n", yytext);}
(if|else|while|int)          {printf("%s : is an keyword", yytext);}
[_a-zA-Z][a-zA-Z0-9]*        {printf("%s :is an identifier\n", yytext);}
(>=|<=|>|<|==|=|[+\-*/])     {printf("%s : is an operator\n", yytext);}
['\";:,()]                   { printf("%s : It is a special character\n", yytext); }
[ \t\n]+                      { /* skip whitespace */ }
.                            {printf("%s : unknown character\n", yytext);}

%%

int yywrap(){
    return 1;
}

int main(){
    FILE *f1 = fopen("lexinput.txt", "r");
    if(f1 == NULL){
        printf("File not found!");
        return 0;
    }
    yyin = f1;
    yylex();
    fclose(f1);
    return 0;
}