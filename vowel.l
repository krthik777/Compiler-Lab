%{
    #include<stdio.h>
    int v = 0;
    int c = 0;
%}

%%
[aeiouAEIOU]        {v++;}
[a-zA-Z]            {c++;}
.                   {}
%%

void main(){
    printf("enter the string\n");
    yylex();
    printf("no of vowels: %d \n No of Consonants: %d\n", v, c);
}

int yywrap(){
    return 1;
}