#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>


typedef struct {
    pid_t pid;
    int number;
} ChildData;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Użycie: %s <liczba_dzieci>\n", argv[0]);
        return 1;
    }
    
    unlink("my_fifo");

    if(mkfifo("my_fifo", 0666) == -1){
        if(errno != EEXIST){
            perror("mkfifo failed");
            return 1;
        }
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Liczba dzieci musi być > 0\n");
        return 1;
    }

    int fd = open("my_fifo", O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open fifo for reading failed");
        return 1;
    }

    for(int i = 0; i < n; i++){
        pid_t pid = fork();
        if(pid == -1){
            perror("fork failed");
            n = i;
            break;
        }
        if(pid == 0){
            int fd = open("my_fifo", O_WRONLY);
            if(fd == -1){
                perror("open fifo for writing failed");
                return 1;
            }

            int child_pid = getpid();
            srand(time(NULL) ^ getpid());
            int random_number = rand();
            ChildData data = { child_pid, random_number };
            if (write(fd, &data, sizeof(data)) != sizeof(data)) {
                perror("write failed");
            }
            close(fd);
            exit(0);
        }
    }
    
    int sum = 0;
    
    int flags = fcntl(fd, F_GETFL);
    fcntl(fd, F_SETFL, flags & ~O_NONBLOCK);

    ChildData data;
    while(read(fd, &data, sizeof(data)) > 0) {
        sum += data.number;
    }
    
    close(fd);

    for (int i = 0; i < n; i++) {
        wait(NULL);
    }

    printf("Suma wylosowanych liczb: %d\n", sum);
    unlink("my_fifo");
    return 0;
}