#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <semaphore.h>

#define BUFFER_SIZE 5
#define TOTAL_ITEMS 10
#define SHM_NAME "/os_lab7_shm"

struct shared_data{
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    sem_t empty;
    sem_t full;
    sem_t mutex;
};

int main(void){
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);

    if(fd == -1) {
        perror("shm_open");
        exit(-1);
    }

    if(ftruncate(fd, sizeof(struct shared_data)) == -1){
        perror("ftruncate");
        exit(-1);
    }

    struct shared_data *shm = mmap(NULL, sizeof(struct shared_data), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    if(shm == MAP_FAILED){
        perror("mmap");
        exit(-1);
    }

    shm->in = 0;
    shm->out = 0;

    sem_init(&shm->empty, 1, BUFFER_SIZE);
    sem_init(&shm->full, 1, 0);
    sem_init(&shm->mutex, 1, 1);

    pid_t pid = fork();

    if(pid < 0){
        perror("fork");
        exit(-1);
    }

    if(pid == 0){

        for(int i = 0; i < TOTAL_ITEMS; i++){
            sem_wait(&shm->full);
            sem_wait(&shm->mutex);

            int item = shm->buffer[shm->out];
            printf("Consumer consumed: %2d (from slot %d)\n", item, shm->out);

            fflush(stdout);

            shm->out = (shm->out + 1) % BUFFER_SIZE;

            sem_post(&shm->mutex);
            sem_post(&shm->empty);

            usleep(500000);
        }

        munmap(shm, sizeof(struct shared_data));
        close(fd);
        exit(0);
    }

    for(int i = 0; i < TOTAL_ITEMS; i++){

        int item = i * 10;
        sem_wait(&shm->empty);
        sem_wait(&shm->mutex);

        shm->buffer[shm->in] = item;
        printf("Producer produced: %2d (in slot %d)\n",
               shm->buffer[shm->in], shm->in);
        fflush(stdout);

        shm->in = (shm->in + 1) % BUFFER_SIZE;

        sem_post(&shm->mutex);
        sem_post(&shm->full);

        usleep(100000);
    }

    wait(NULL);

    sem_destroy(&shm->empty);
    sem_destroy(&shm->full);
    sem_destroy(&shm->mutex);

    munmap(shm, sizeof(struct shared_data));
    close(fd);
    shm_unlink(SHM_NAME);

    printf("\nAll items produced and consumed. Shared memory removed.\n");
    return 0;
}