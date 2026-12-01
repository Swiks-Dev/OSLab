#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void){
    pid_t pid;
    pid = fork();

    if(pid < 0){
        printf("Fork Failed\n");
        exit(1);
    }

    else if(pid == 0){
        printf("Child Process pid: %d\n", getpid());
        exit(0);
    }
    else{
        printf("waiting for child to finish\n");
        wait(NULL);
        printf("Child Process pid: %d\n", getpid());
    }
    return 0;
}