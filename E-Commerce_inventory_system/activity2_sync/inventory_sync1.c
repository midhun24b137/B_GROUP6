#include <stdio.h>
#include <pthread.h>

int inventory = 100;  // shared inventory

void* process_order(void* arg)
{
    int order = 10;

    printf("Thread %ld processing order...\n", pthread_self());

    int temp = inventory;
    temp = temp - order;   // update
    inventory = temp;

    printf("Remaining inventory: %d\n", inventory);

    return NULL;
}

int main()
{
    pthread_t threads[5];

    for(int i=0;i<5;i++)
        pthread_create(&threads[i], NULL, process_order, NULL);

    for(int i=0;i<5;i++)
        pthread_join(threads[i], NULL);

    printf("\nFinal inventory: %d\n", inventory);

    return 0;
}