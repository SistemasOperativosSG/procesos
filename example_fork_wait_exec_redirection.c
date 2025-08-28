#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    printf("Hola, (pid:%d)\n", getpid());
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    }else if(rc == 0) {
       // hijo: redirecciona salida estandar a un archivo
       close(STDOUT_FILENO);
       open("./example_fork_wait_exec_redirection.output", O_CREAT | O_WRONLY | O_TRUNC, S_IRWXU); 
       // ahora ejecuta "wc".
        char *myargs[3];
        myargs[0] = "wc"; // programa: "wc"
        myargs[1] = "example_fork_wait_exec_redirection.c"; // argumento: input file
        myargs[2] = NULL;  // marca el final del arreglo
        execvp(myargs[0], myargs); // corre "wc" word count
        printf("Esto no se deberia ver\n");
    }else {
        int rc_wait = wait(NULL);
        printf("Padre de %d (rc_wait:%d) (pid:%d)\n",rc, rc_wait, getpid());
    }
    return 0;
}