%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    FILE *valid_out, *invalid_out;
    extern FILE *yyin;

    int yylex();
    void yyerror(const char *s);
%}

%union{
    char *str;
}

%token <str> VALID_EMAIL;
%token <str> INVALID_EMAIL;

%%

input:  
        | input email
        ;

email:  VALID_EMAIL             {fprintf(valid_out, "%s\n", $1); free($1);}
        | INVALID_EMAIL         {fprintf(invalid_out, "%s\n", $1); free($1);}
        ;

%%

void yyerror(const char *s){
    fprintf(stderr, "error: %s\n", s);
}

int main(int argc, char *argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage: %s <inputfile>\n", argv[0]);
        exit(1);
    }

    yyin = fopen(argv[1], "r");

    if (!yyin) {
        perror("Cannot open input file");
        exit(1);
    }

    valid_out = fopen("valid_emails.txt", "w");
    invalid_out = fopen("invalid_emails.txt", "w");
    if (!valid_out || !invalid_out) {
        perror("Cannot open output files");
        exit(1);
    }

    yyparse();

    printf("Output saved in valid_emails.txt and invalid_emails.txt\n");
    fclose(yyin);
    fclose(valid_out);
    fclose(invalid_out);
    return 0;
}