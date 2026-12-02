// Solving Dining Philosophers' Problem using Semaphores
// Deadlock is prevented by resource ordering: every philosopher picks up
// the lower-numbered chopstick first, so a circular wait cannot form.
#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
#include<semaphore.h>

#define NUM_PHILOSOPHERS 5
#define MEALS 3

sem_t chopsticks[NUM_PHILOSOPHERS];

void* philosopher(void* num)
{
    int id=*((int*)num);
    int left=id;
    int right=(id+1)%NUM_PHILOSOPHERS;
    int first=(left<right)?left:right;
    int second=(left<right)?right:left;

    for(int meal=1;meal<=MEALS;meal++)
    {
        printf("Philosopher %d is thinking...\n",id);
        sem_wait(&chopsticks[first]);
        sem_wait(&chopsticks[second]);
        printf("\tPhilosopher %d is eating (meal %d)...\n",id,meal);
        sleep(1);

        sem_post(&chopsticks[second]);
        sem_post(&chopsticks[first]);
        printf("\t\tPhilosopher %d finished eating...\n",id);
    }
    return NULL;
}

int main()
{
    pthread_t philosophers[NUM_PHILOSOPHERS];
    int ids[NUM_PHILOSOPHERS];

    for(int i=0;i<NUM_PHILOSOPHERS;i++)
    {
        sem_init(&chopsticks[i],0,1);
        ids[i]=i;
    }

    for(int i=0;i<NUM_PHILOSOPHERS;i++)
    {
        pthread_create(&philosophers[i],NULL,philosopher,&ids[i]);
    }

    for(int i=0;i<NUM_PHILOSOPHERS;i++)
    {
        pthread_join(philosophers[i],NULL);
    }

    for(int i=0;i<NUM_PHILOSOPHERS;i++)
    {
        sem_destroy(&chopsticks[i]);
    }

    printf("All philosophers have finished eating\n");
    return 0;
}
