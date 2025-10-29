%{
    #include<stdio.h>
%}

%%

[0-9]*[24680]           {printf("its an even number\n");}
[0-9]*[13579]           {printf("its odd number");}

%%

void main(){
    printf("enter the number to check:\n");
    yylex();
}

int yywrap(){
    return 1;
}