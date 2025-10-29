#include<stdio.h>
#include<string.h>
#include<stdlib.h>


void main(){
    FILE *fp;
    fp = fopen("input.txt", "r");
    int states=3, i=0;
    int epsilon[10][10] = {0};


    char state[10], input[10], res[10];
    while (fscanf(fp, "%s %s %s", state, input, res) == 3) {
        printf("State: %s, Input: %s, Result: %s\n", state, input, res);
        int from = atoi(state+1);
        int to = atoi(res+1);
        if(strcmp(input,"e")==0){
            epsilon[from][to] = 1;


            for(int j=0; j<states; j++){
                if(epsilon[j][from]){
                    epsilon[j][to] = 1;
                }


                if(epsilon[to][j]){
                    epsilon[from][j] = 1;
                }
            }
        }
        if(from>states) states=from;
        if(to>states) states=to;
    }


    printf("\nEpsilon transitions:\n");
    for (int i = 0; i < states; i++) {
        for (int j = 0; j < states; j++) {
            if (epsilon[i][j]) {
                printf("q%d -> q%d (ε)\n", i, j);
            }
        }
    }
}
