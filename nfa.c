#include <stdio.h>
#include <string.h>

char result[20][20], copy[3], states[20][20];

int already_in_result(char *s, int n) {
    for (int i = 0; i < n; i++)
        if (strcmp(result[i], s) == 0)
            return 1;
    return 0;
}

void add_state(char a[3], int *i) {
    strcpy(result[*i], a);
    (*i)++;
}

void display(int n) {
    printf("\nEpsilon Closure of %s = { ", copy);
    for (int k = 0; k < n; k++)
        printf("%s ", result[k]);
    printf("}\n");
}

int main() {
    FILE *INPUT = fopen("input.txt", "r");
    if (!INPUT) {
        printf("Cannot open input.txt\n");
        return 1;
    }

    int n;
    printf("Enter the number of states: ");
    scanf("%d", &n);

    printf("Enter the states:\n");
    for (int k = 0; k < n; k++)
        scanf("%s", states[k]);

    for (int k = 0; k < n; k++) {
        int i = 0;
        char state[3], state1[3], state2[3], input[3];
        strcpy(state, states[k]);
        strcpy(copy, state);
        add_state(state, &i);

        // Expand epsilon closure iteratively
        int index = 0;
        while (index < i) {
            rewind(INPUT);
            while (fscanf(INPUT, "%s %s %s", state1, input, state2) != EOF) {
                if (strcmp(state1, result[index]) == 0 && strcmp(input, "e") == 0) {
                    if (!already_in_result(state2, i))
                        add_state(state2, &i);
                }
            }
            index++;
        }

        display(i);
    }

    fclose(INPUT);
    return 0;
}
