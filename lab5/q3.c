#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("The number of arguments must be 3\n");
        return 1;
    }

    int a = atoi(argv[1]);
    int b = atoi(argv[2]);

    if( !(a > 0 && a <= 50 && b > 0 && b <= 50) ){
        printf("The numbers must be between 0 and 50\n");
        return 2;
    }

    pid_t pid = fork();

    if(pid < 0){
        printf("Fork failed\n");
        return 3;
    }
    else if(pid == 0){
        int sum = a + b;
        exit(sum);
    }
    else{
        int status;
        wait(&status);
        if( WIFEXITED(status) ) printf("Sum = %d\n", WEXITSTATUS(status));
    }
    return 0;
}