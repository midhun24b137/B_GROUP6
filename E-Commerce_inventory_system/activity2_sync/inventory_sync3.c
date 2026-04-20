#include <stdio.h>
#include <pthread.h>

int inventory = 100;
pthread_spinlock_t spin;

void* process_order(void* arg)
{
    int order = 10;

    pthread_spin_lock(&spin);

    int temp = inventory;
    temp = temp - order;
    inventory = temp;

    printf("Thread %ld updated inventory: %d\n", pthread_self(), inventory);

    pthread_spin_unlock(&spin);

    return NULL;
}

int main()
{
    pthread_t threads[5];

    pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE);

    for(int i=0;i<5;i++)
        pthread_create(&threads[i], NULL, process_order, NULL);

    for(int i=0;i<5;i++)
        pthread_join(threads[i], NULL);

    pthread_spin_destroy(&spin);

    printf("\nFinal inventory: %d\n", inventory);

    return 0;
}