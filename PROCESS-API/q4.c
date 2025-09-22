/* QUESTION:
Write a program that calls fork() and then calls some form of
exec() to run the program /bin/ls. See if you can try all of the
variants of exec(), including (on Linux) execl(), execle(),
execlp(), execv(), execvp(), and execvpe(). Why do
you think there are so many variants of the same basic call?
*/


/*ANSEWR:

experiment result:


on experiment result:
each of this variations
exec is the prifix
[l] --> pass args as a list
[v] --> pass args as a vector
[p] --> don't give the exact pass of the comand you wanna run instead exec looks for it in the path
[e] --> pass in the environment to exec manually instead of inheriting it

*/



/**QUESTION:. 
 * Now write a program that uses wait() to wait for the child process
to finish in the parent. What does wait() return? What happens if
you use wait() in the child?



ANSEWR:
the wait returns the id of the process we were waiting for it to terminate
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/wait.h>

int
main(int argc, char *argv[]){
    
    pid_t id = fork();
    if(id <0){
        printf("failed forl");
    }
    else if(id == 0){
        // const char *args[4];
        // args[0] = "ls";
        // args[1] = "-l";
        // args[2] = "-a";
        // args[3] = NULL;
        const char *args[]= {"ls", "-l", "-a", NULL};
        execvp("ls",args);
        printf("we do not even get here\n");
    }
    else{
        pid_t r_id = waitpid(id,NULL,0);
        printf("child(%d) is terminated\n", r_id);
    }
}


