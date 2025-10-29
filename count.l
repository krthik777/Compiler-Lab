%{
    #include<stdio.h>
    #include<stdlib.h>

    int print_count = 0;
    int scan_count = 0;

    extern FILE *yyin;
%}

%%

"printf"            {print_count++; fprintf(yyout,"writef");}
"scanf"             {scan_count++; fprintf(yyout, "readf");}

%%

int yywrap(){
    return 1;
}

void main(){
    yyin = fopen("lexinput.txt", "r");
    yyout = fopen("output.txt", "w");

    yylex();

    printf("No of printf statement: %d,\n No of scanf statement: %d\n", print_count, scan_count);

}