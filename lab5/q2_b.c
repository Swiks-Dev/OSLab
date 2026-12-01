#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void){
    pid_t pid = fork();
      
    if(pid < 0){
        printf("Fork failed\n");
        return -1;
    }
    else if(pid == 0){
        exit(0);
        printf("\nFor child\n pid: %d\n Parent pid: %d\n", getpid(), getppid());
    }
    else{
        printf("\nFor Parent\n pid: %d\n Child pid: %d\n Parent pid: %d\n", getpid(), pid, getppid());
        sleep(5);
        wait(NULL);
    }
    return 0; 
}