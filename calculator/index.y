%{
    #include <stdio.h>
    int flag = 0;
%}

%token NUMBER;

%left '+' '-'
%left '*' '/' '%'
%left '(' ')'

%%

ArithmeticExpression : E{
                            printf("result: %d\n", $1);
                            return 0;
                        }

E:  E'+'E{$$ = $1+$3;}
    |E'-'E {$$ = $1-$3;}
    |E'*'E {$$ = $1*$3;}
    |E'/'E {$$ = $1/$3;}
    |E'%'E {$$ = $1%$3;}
    |'('E')' {$$ = $2;}
    |NUMBER {$$ = $1;}
    ;

%%

void main(){
    printf("\n Enter the ArithmeticExpression:\n");
    yyparse();

    if(flag == 0)
        printf("entered operation is valid\n");
}

void yyerror(const char *s){
    printf("entered ArithmeticExpression is invalid: %s\n\n", s);
    flag = 1;
}