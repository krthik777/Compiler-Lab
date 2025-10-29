#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

int isKeyword(char *str){
    char *KW[] = {"int", "char", "float", "if", "else", "while", "do", "return", "void", "printf", "scanf", "main"};
    int KW_count = 13;
    for (int i = 0; i < KW_count; i++){
        if(strcmp(str, KW[i]) == 0){
            return 1;
        }
    }
    return 0;
}


int main(){
    FILE *f1 = fopen("lexinput.txt", "r");
    char ch, str[100];
    int i = 0;

    if(f1 == NULL){
        printf("file not opening!!\n");
        return 0;
    }

    // Print table header
    printf("\n--------------------------------------------\n");
    printf("| %-15s | %-20s |\n", "Lexeme", "Token Type");
    printf("--------------------------------------------\n");

    while((ch = fgetc(f1)) != EOF){
        if(isspace(ch)){
            continue;
        }

        if(isalpha(ch) || ch == '_'){
            i = 0;
            str[i++] = ch;
            while((ch = fgetc(f1)) != EOF && (isalnum(ch) || ch == '_')){
                str[i++] = ch;
            }
            str[i] = '\0';

             if (isKeyword(str))
                printf("| %-15s | %-20s |\n", str, "Keyword");
            else
                printf("| %-15s | %-20s |\n", str, "Identifier");

            ungetc(ch, f1); // push back last char
        }

        else if(isdigit(ch)){
            i = 0;
            str[i++] = ch;
            int hasDot = 0;

            while((ch = fgetc(f1)) != EOF && (isdigit(ch) || ch == '.')){
                if(ch == '.')
                    hasDot = 1;
                str[i++] = ch;

            }
            str[i] = '\0';

            if (hasDot)
                printf("| %-15s | %-20s |\n", str, "Float Literal");
            else
                printf("| %-15s | %-20s |\n", str, "Integer Literal");

            ungetc(ch, f1);
        }

        else if(ch == '"'){
            i = 0; 
            str[i++] = ch;
            while((ch = fgetc(f1)) != EOF && ch != '"'){
                str[i++] = ch;
            }
            str[i++] = '"';
            str[i] = '\0';
            printf("| %-15s | %-20s |\n", str, "String Literal");
        }

        else if(ch == '/'){
            char next = fgetc(f1);

            if(next == '/'){
                while((ch = fgetc(f1)) != EOF && ch != '\n');
            }

            else if(next == '*'){
                char prev = 0;
                while ((ch = fgetc(f1)) != EOF){
                    if(prev == '*' && ch == '/')
                        break;
                    prev = ch;
                }
            }

            else { // division operator
                printf("| %-15c | %-20s |\n", ch, "Operator");
                ungetc(next, f1);
            }
        }

         else if (ch == '+' || ch == '-' || ch == '=' ||
                 ch == '<' || ch == '>' || ch == '!') {
            char next = fgetc(f1);

            if (next == '=' ||
                (ch == '+' && next == '+') ||
                (ch == '-' && next == '-')) {
                printf("| %-15c%c | %-20s |\n", ch, next, "Operator");
            } else {
                printf("| %-15c | %-20s |\n", ch, "Operator");
                ungetc(next, f1);
            }
        }

        // Special symbols
        else if (ch == ';' || ch == ',' ||
                 ch == '(' || ch == ')' ||
                 ch == '{' || ch == '}') {
            printf("| %-15c | %-20s |\n", ch, "Special Symbol");
        }
    }

    printf("--------------------------------------------\n");
    fclose(f1);
    return 0;
}