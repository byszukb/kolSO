#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){
    if(mkfifo("fifo_A", 0666) == -1){
        if(errno != EEXIST){
            perror("mkfifo failed");
            return 1;
        }
    }

    if(mkfifo("fifo_B", 0666) == -1){
        if(errno != EEXIST){
            perror("mkfifo failed");
            return 1;
        }
    }

    pid_t child = fork();
    if(child == -1){
        perror("fork failed");
        return 1;
    }

    if(child == 0){
        int fd_A_child = open("fifo_A", O_RDONLY);
        if(fd_A_child == -1){
            perror("child: open fifo_A for reading failed");
            return 1;
        }
        char buffer[5];
        read(fd_A_child, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        close(fd_A_child);
        int fd_B_child = open("fifo_B", O_WRONLY);
        if(fd_B_child == -1){
            perror("child: open fifo_B for writing failed");
            return 1;
        }
        char message_B[5] = "PONG";
        write(fd_B_child,message_B, sizeof(message_B));
        close(fd_B_child);
        exit(0);
    }

    int fd_A = open("fifo_A", O_WRONLY);
    if(fd_A == -1){
        perror("open fifo_A for writing failed");
        return 1;
    }

    char message_A[5] = "PING";
    write(fd_A, message_A, sizeof(message_A));
    close(fd_A);

    int fd_B = open("fifo_B", O_RDONLY);
    if(fd_B == -1){
        perror("open fifo_B for reading failed");
        return 1;
    }

    char buffer[5];
    read(fd_B, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    close(fd_B);
    waitpid(child, NULL, 0);
    unlink("fifo_A");
    unlink("fifo_B");

    return 0;
}