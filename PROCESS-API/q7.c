
/* QUESTION:
Write a program that creates a child process, and then in the child
closes standard output (STDOUT FILENO). What happens if the child
calls printf() to print some output after closing the descriptor?
*/


/*ANSEWR:
WELL! IT DOES NOT PRINT ANYWHERE DOES IT!?!?!
FUN FACTS: WHenever you open() a. new one it will take the smallest fre fd no. which is STOUT so now your file fd is 1 which results in the pointf writing directly to the file 
fun fun fun
*/



#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

int
main(int argc, char *argv[]){
    pid_t id = fork();
    if(id<0){
        printf("failed to fork");
    }
    else if(id==0){
        int cr = close(STDOUT_FILENO);
        if(cr<0){printf("failed to close");}
        open("q7output.txt", O_WRONLY |O_CREAT | O_TRUNC, S_IRWXU );
        printf("stdout is closed where am I writing to");
    }
    else{
        pid_t t_id = wait(NULL);
        printf("chile %d is terminated", t_id);
    }
}