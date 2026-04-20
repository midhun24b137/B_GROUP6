#include <stdio.h>

#define P 4   // Number of packers (processes)
#define R 4   // Number of resources

int main() {

    int allocation[P][R] = {
        {1,0,1,0},
        {1,1,0,1},
        {0,1,1,0},
        {1,0,0,1}
    };

    int max[P][R] = {
        {2,1,1,1},
        {1,2,1,1},
        {1,1,2,1},
        {2,1,1,2}
    };

    int available[R] = {1,1,1,1};

    int need[P][R];
    int finish[P] = {0};
    int safeSeq[P];
    int i,j,k;
    int count = 0;

    // Calculate NEED matrix
    printf("Need Matrix:\n");
    for(i=0;i<P;i++){
        for(j=0;j<R;j++){
            need[i][j] = max[i][j] - allocation[i][j];
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    while(count < P){

        int found = 0;

        for(i=0;i<P;i++){

            if(finish[i] == 0){

                int flag = 0;

                for(j=0;j<R;j++){
                    if(need[i][j] > available[j]){
                        flag = 1;
                        break;
                    }
                }

                if(flag == 0){

                    for(k=0;k<R;k++)
                        available[k] += allocation[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0){
            printf("System is NOT in safe state (Deadlock possible)\n");
            return 0;
        }
    }

    printf("\nSystem is in SAFE STATE\nSafe Sequence: ");

    for(i=0;i<P;i++)
        printf("P%d ", safeSeq[i]);

    printf("\n");

    return 0;
}