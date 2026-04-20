#include <stdio.h>
#include <pthread.h>

int inventory = 100;
pthread_mutex_t lock;

void* process_order(void* arg)
{
    int order = 10;

    pthread_mutex_lock(&lock);

    int temp = inventory;
    temp = temp - order;
    inventory = temp;

    printf("Thread %ld updated inventory: %d\n", pthread_self(), inventory);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main()
{
    pthread_t threads[5];

    pthread_mutex_init(&lock, NULL);

    for(int i=0;i<5;i++)
        pthread_create(&threads[i], NULL, process_order, NULL);

    for(int i=0;i<5;i++)
        pthread_join(threads[i], NULL);

    pthread_mutex_destroy(&lock);

    printf("\nFinal inventory: %d\n", inventory);

    return 0;
}