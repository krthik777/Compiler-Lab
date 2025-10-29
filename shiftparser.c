#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char ip_sym[15], stack[15];
int ip_ptr = 0, str_ptr = 0, len, i;
char temp[2], temp2[2];
char act[15];

int check();

int main() {
    printf("\n\t\tSHIFT REDUCE PARSER\n");
    printf("\nGRAMMAR\n");
    printf("\nE->E+E\nE->E/E\nE->E*E\nE->a/b\n");
    
    printf("\nEnter the input symbol:\t");
    scanf("%s", ip_sym);

    printf("\n\tStack Implementation Table");
    printf("\nStack\t\tInput symbol\t\tAction");
    printf("\n----\t\t------------\t\t------\n");
    
    printf("\n$\t\t%s$\t\t\t--", ip_sym);
    
    strcpy(act, "shift ");
    temp[0] = ip_sym[ip_ptr];
    temp[1] = '\0';
    strcat(act, temp);
    
    len = strlen(ip_sym);

    for (i = 0; i < len; i++) {
        stack[str_ptr] = ip_sym[ip_ptr];
        stack[str_ptr + 1] = '\0';
        ip_sym[ip_ptr] = ' ';
        ip_ptr++;
        
        printf("\n$%s\t\t%s$\t\t%s", stack, ip_sym, act);

        strcpy(act, "shift ");
        temp[0] = ip_sym[ip_ptr];
        temp[1] = '\0';
        strcat(act, temp);

        check();
        str_ptr++;
    }

    check();
    return 0;
}

int check() {
    int flag = 0;
    temp2[0] = stack[str_ptr];
    temp2[1] = '\0';

    // REDUCE: E -> a / b
    if (temp2[0] == 'a' || temp2[0] == 'b') {
        stack[str_ptr] = 'E';
        stack[str_ptr + 1] = '\0';
        printf("\n$%s\t\t%s$\t\tE->%s", stack, ip_sym, temp2);
        flag = 1;
    }

    // REDUCE: E -> E+E / E*E / E/E
    if (!strcmp(stack, "E+E") || !strcmp(stack, "E*E") || !strcmp(stack, "E/E")) {
        if (!strcmp(stack, "E+E")) {
            strcpy(stack, "E");
            printf("\n$%s\t\t%s$\t\tE->E+E", stack, ip_sym);
        } else if (!strcmp(stack, "E/E")) {
            strcpy(stack, "E");
            printf("\n$%s\t\t%s$\t\tE->E/E", stack, ip_sym);
        } else {
            strcpy(stack, "E");
            printf("\n$%s\t\t%s$\t\tE->E*E", stack, ip_sym);
        }
        str_ptr = 0;
        flag = 1;
    }

    // ACCEPT condition
    if (!strcmp(stack, "E") && ip_ptr == len) {
        printf("\n$%s\t\t%s$\t\tACCEPT\n", stack, ip_sym);
        exit(0);
    }

    // REJECT condition
    if (flag == 0) {
        printf("\n%s\t\t\t%s\t\tREJECT\n", stack, ip_sym);
        exit(0);
    }

    return 0;
}
