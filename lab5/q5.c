#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int main(){
    int f;
    char buff[10];

    f = open("seeking", O_RDWR);
    if(f < 0){
        perror("Open");
        return 1;
    }
    read(f, buff, 10);
    write(1, buff, 10);

    lseek(f, 10, SEEK_CUR);

    read(f, buff, 10);
    write(1, buff, 10);

    printf("\n");
    close(f);
    return 0;
}