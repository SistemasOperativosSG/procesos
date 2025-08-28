#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    printf("Hola, (pid:%d)\n", getpid());
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        return 1;
    }else if(rc == 0) {
        printf("Hola, soy el hijo (pid:%d)\n", getpid());
    }else {
        printf("Hola, soy el padre (pid:%d)\n", getpid());
    }
    return 0;
}