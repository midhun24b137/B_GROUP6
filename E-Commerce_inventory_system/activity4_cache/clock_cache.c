//C Program (clock_cache.c)

#include <stdio.h>

#define FRAMES 8
#define REF_SIZE 50

int search(int frame[], int product)
{
    for(int i=0;i<FRAMES;i++)
    {
        if(frame[i]==product)
        return i;
    }
    return -1;
}

void printFrames(int frame[])
{
    for(int i=0;i<FRAMES;i++)
    {
        if(frame[i]==-1)
            printf("- ");
        else
            printf("%d ",frame[i]);
    }
    printf("\n");
}

void clockAlgorithm(int ref[])
{
    int frame[FRAMES];
    int refbit[FRAMES];
    int pointer=0;
    int faults=0;

    for(int i=0;i<FRAMES;i++)
    {
        frame[i]=-1;
        refbit[i]=0;
    }

    for(int i=0;i<REF_SIZE;i++)
    {
        int pos = search(frame,ref[i]);

        if(pos!=-1)
        {
            refbit[pos]=1;
        }

        else
        {
            while(refbit[pointer]==1)
            {
                refbit[pointer]=0;
                pointer=(pointer+1)%FRAMES;
            }

            frame[pointer]=ref[i];
            refbit[pointer]=1;
            pointer=(pointer+1)%FRAMES;
            faults++;

            printf("Product %d loaded -> ",ref[i]);
            printFrames(frame);
        }
    }

    printf("\nTotal Cache Miss (Page Faults) = %d\n",faults);
}

int main()
{
    int ref[REF_SIZE];

    printf("Enter 50 product views:\n");

    for(int i=0;i<REF_SIZE;i++)
        scanf("%d",&ref[i]);

    clockAlgorithm(ref);

    return 0;
}