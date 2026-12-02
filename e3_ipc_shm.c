// IPC using Shared memory
// The child process writes a message into a shared memory segment;
// the parent waits for the child to finish, then reads the message.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>

#define SHM_SIZE 1024

int main()
{
    int shmid = shmget(IPC_PRIVATE, SHM_SIZE, 0666|IPC_CREAT);
    if(shmid==-1){
        perror("shmget failed");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if(pid==-1)
    {
        perror("Fork failed");
        shmctl(shmid, IPC_RMID, NULL);
        exit(EXIT_FAILURE);
    }

    if(pid==0)
    {
        // Child: attach, write, detach
        char* str = (char*)shmat(shmid,NULL,0);
        if(str==(char*)-1)
        {
            perror("Child: shmat failed");
            exit(EXIT_FAILURE);
        }

        printf("Child (PID %d) - Write Data: ", getpid());
        fflush(stdout);
        if(fgets(str, SHM_SIZE, stdin)==NULL)
        {
            strcpy(str, "(no input)\n");
        }

        shmdt(str);
        exit(EXIT_SUCCESS);
    }

    // Parent: wait for the child to finish writing, then read
    waitpid(pid, NULL, 0);

    char* str = (char*)shmat(shmid,NULL,0);
    if(str==(char*)-1)
    {
        perror("Parent: shmat failed");
        shmctl(shmid, IPC_RMID, NULL);
        exit(EXIT_FAILURE);
    }

    printf("Parent (PID %d) - Data read from shared memory:\n%s", getpid(), str);

    // Detach and remove the shared memory segment
    shmdt(str);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}
