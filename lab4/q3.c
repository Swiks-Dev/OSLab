#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
    printf("Before execv() call\n");

    char *args[] = {"/bin/ls", "-la", NULL};

    execv("/bin/ls", args);
    printf("execv() failed\n");
    
    return 0;
}

