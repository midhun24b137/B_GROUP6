#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 30

typedef struct {
    int id;
    int isPrime;      // 1 = Prime, 0 = Regular
    int processingTime;
    int arrivalTime;
    int waitingTime;
} Order;

int main() {

    Order orders[N];
    Order prime[N], regular[N];
    int pCount = 0, rCount = 0;

    srand(time(NULL));

    printf("===== HYBRID ORDER SCHEDULER (Simple Version) =====\n\n");

    /* Generate 30 orders */
    for(int i = 0; i < N; i++) {
        orders[i].id = i + 1;
        orders[i].isPrime = rand() % 2;      // Random Prime/Regular
        orders[i].processingTime = (rand() % 5) + 1;  // 1–5 units
        orders[i].arrivalTime = i;

        if(orders[i].isPrime)
            prime[pCount++] = orders[i];
        else
            regular[rCount++] = orders[i];
    }

    int currentTime = 0;
    int totalWaitPrime = 0, totalWaitRegular = 0;

    printf("Processing Orders:\n\n");

    /* Process Prime Orders First (FCFS) */
    for(int i = 0; i < pCount; i++) {
        prime[i].waitingTime = currentTime - prime[i].arrivalTime;
        if(prime[i].waitingTime < 0)
            prime[i].waitingTime = 0;

        printf("Order %2d (Prime)   Waiting Time: %d\n",
               prime[i].id, prime[i].waitingTime);

        currentTime += prime[i].processingTime;
        totalWaitPrime += prime[i].waitingTime;
    }

    /* Process Regular Orders (FCFS) */
    for(int i = 0; i < rCount; i++) {
        regular[i].waitingTime = currentTime - regular[i].arrivalTime;
        if(regular[i].waitingTime < 0)
            regular[i].waitingTime = 0;

        printf("Order %2d (Regular) Waiting Time: %d\n",
               regular[i].id, regular[i].waitingTime);

        currentTime += regular[i].processingTime;
        totalWaitRegular += regular[i].waitingTime;
    }

    /* Fairness Metrics */
    printf("\n===== Results =====\n");

    if(pCount > 0)
        printf("Average Waiting Time (Prime): %.2f\n",
               (float)totalWaitPrime / pCount);

    if(rCount > 0)
        printf("Average Waiting Time (Regular): %.2f\n",
               (float)totalWaitRegular / rCount);

    printf("Total Processing Time: %d\n", currentTime);

    return 0;
}