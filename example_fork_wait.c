#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    printf("Hola, (pid:%d)\n", getpid());
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    }else if(rc == 0) {
        printf("Hola, soy el hijo (pid:%d)\n", getpid());
    }else {
        int rc_wait = wait(NULL);
        printf("Padre de %d (rc_wait:%d) (pid:%d)\n",rc, rc_wait, getpid());
    }
    return 0;
}