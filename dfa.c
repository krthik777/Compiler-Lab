#include <stdio.h>
#include <string.h>

int main(){
    char str[100];
    printf("DFA to collect string ending wiuth 'ab' \n\n");
    printf("enter the string:\n");
    scanf("%s", str);

    int state  = 0;

    for (int i = 0; i < strlen(str); i++){
        char ch = str[i];   

        switch(state){
            case 0:
                if(ch == 'a') state = 1;
                else if(ch == 'b') state = 0;
                else {goto invalid_char;}
                break;

            case 1:
                if(ch == 'a') state = 1;
                else if(ch == 'b') state = 2;
                else {goto invalid_char;}
                break;
            case 2:
                if(ch == 'a') state = 1;
                else if(ch == 'b') state = 0;
                else {goto invalid_char;}
                break;
        }
    }
    if(state == 2)
        printf("the string is accepted by dfa!!\n");
    else
        printf("string rejeted!!!%d\n", state);

    return 0;

    invalid_char:
        printf("Invalid charcter, only 'a' and 'b' are permitted!!!\n");
}