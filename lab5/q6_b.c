#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main(void){
    int f, f1;
    char buff[10];
    f = open("seeking", O_RDWR);
    f1 = lseek(f, -1, SEEK_CUR);

    printf("The file pointer is at position: %d\n", f1);
    read(f, buff, 10);
    write(1, buff, 10);
    
    printf("\n");
    return 0;
}