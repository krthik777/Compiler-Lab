%{
    #include <stdio.h>
    #include <stdlib.h>

    extern char *yytext;
    int yylex(void);

    void yyerror(const char *msg);
%}

%token ID

%%

Start: ID{printf("Valid Identifier: %s\n", yytext);};

%%
void yyerror(const char *msg){
    printf("invalid identifier");
}


int main(){
    printf("enter a variable name:");
    yyparse();
    return 0;
}