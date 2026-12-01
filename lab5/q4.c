#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
    int x = 10;
    pid_t pid = fork();
    if (pid < 0) return -1;
    else if(pid == 0){
        printf("Child Process: x = %d\n", x);
        x = x + 5;
        printf("Child Process: x = x + 5 = %d\n", x);
    }
    else{
        wait(NULL);
        printf("Parent Process: x = %d\n", x);
    }
}