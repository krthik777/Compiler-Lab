#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char input[100];
int i = 0, error = 0;

void printAction(const char *action) {
    printf("%-10s\t%s\n", input + i, action);
}

void E();
void Eprime();
void T();
void Tprime();
void F();

int main() {
    printf("Enter the string to be parsed: ");
    gets(input);

    printf("\nINPUT\t\tACTION\n----------------------------\n");
    E();

    if (strlen(input) == i && error == 0)
        printf("\nString is successfully parsed!\n");
    else
        printf("\nString rejected!\n");
    return 0;
}

void E() {
    printAction("E -> T E'");
    T();
    Eprime();
}

void Eprime() {
    if (input[i] == '+') {
        printAction("E' -> + T E'");
        i++;
        T();
        Eprime();
    } else {
        printAction("E' -> ε");
    }
}

void T() {
    printAction("T -> F T'");
    F();
    Tprime();
}

void Tprime() {
    if (input[i] == '*') {
        printAction("T' -> * F T'");
        i++;
        F();
        Tprime();
    } else {
        printAction("T' -> ε");
    }
}

void F() {
    if (isalpha(input[i])) {
        printAction("F -> N");
        printAction("N -> a/b/c");
        i++;
    } else if (input[i] == '(') {
        printAction("F -> (E)");
        i++;
        E();
        if (input[i] == ')') i++;
        else error = 1;
    } else error = 1;
}
