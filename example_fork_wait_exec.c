#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
//./example_fork_wait_exec 
int main(int argc, char *argv[]) {
    printf("Hola, (pid:%d)\n", getpid());
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    }else if(rc == 0) {
        printf("Hola, soy el hijo (pid:%d)\n", getpid());
        char *myargs[4];
        myargs[0] = "wc"; // programa: "wc"
        myargs[1] = "-l"; // programa: "wc"
        myargs[2] = "example_fork_wait_exec.c"; // argumento: input file
        myargs[3] = NULL;  // marca el final del arreglo
        execvp(myargs[0], myargs); // corre "wc" word count
        printf("Esto no se deberia ver\n");
    }else {
        int rc_wait = wait(NULL);
        printf("Padre de %d (rc_wait:%d) (pid:%d)\n",rc, rc_wait, getpid());
    }
    return 0;
}