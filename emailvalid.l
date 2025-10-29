%{
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
bool valid = false;
%}

%%

[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}          {valid = true;}

.|\n                                                    {}

%%

int main(){
    printf("enter the mail to check\n");
    yylex();

    if(valid)
        printf("valid email id!!\n");
    else
        printf("Invalid email id!!\n");
}

int yywrap(){
    return 1;
}