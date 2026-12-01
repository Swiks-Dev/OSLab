#include <unistd.h>
#include <stdio.h>

int main(void){
    fork();
    fork() && fork() || fork();
    fork();

    printf("Fork you\n");
    return 0;
}