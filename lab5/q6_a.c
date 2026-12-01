#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void){
    int f, f1;
    char buff[10];

    f = open("seeking", O_RDWR);
    f1 = lseek(f, 10, SEEK_SET);

    printf("The pointer is at postion: %d\n", f1);
    printf("The pointer is at postion: %d\n", f);

    read(f, buff, 10);
    write(1, buff, 10);

    printf("\n");
    return 0;
}