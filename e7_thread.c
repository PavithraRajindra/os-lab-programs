// Creation of Threads
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

void* threadFunc(void* arg)
{
    int threadNum =*((int*)arg);
    printf("Hello from thread %d\n",threadNum);
    return NULL;
}

int main()
{
    int n;

    printf("Enter number of threads to be created: ");
    if(scanf("%d",&n)!=1 || n<=0)
    {
        printf("Please enter a positive integer\n");
        return 1;
    }

    pthread_t threads[n];
    int threadArgs[n];

    for(int i=0;i<n;i++)
    {
        threadArgs[i]=i+1;
        if(pthread_create(&threads[i], NULL, threadFunc, &threadArgs[i])!=0)
        {
            perror("Thread creation failed");
            return 1;
        }
    }

    for(int i=0;i<n;i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished execution\n");
    return 0;
}
