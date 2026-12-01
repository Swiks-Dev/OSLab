#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(){

    int fd1, fd2;
    char buffer[100];
    char *data = "This is a a string having words\n";

    // O_CREAT: Create the file if it does not exist
    // O_WRONLY: Open the file for writing only
    // O_TRUNC: Erase existing contents if the file already exists
    // O_RDONLY: The file is opened in read only mode

    fd1 = open("file.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644); // 0644 permission ow-gr-ot
    if(fd1 < 0) return -1;
    write(fd1, data, strlen(data));
    close(fd1);

    fd2 = open("file.txt", O_RDONLY);
    if(fd2 < 0) return -1;
    int n = read(fd2, buffer, sizeof(buffer));
    buffer[n] = '\0';

    printf("Text of the File:\n%s", buffer);
    close(fd2);
}
