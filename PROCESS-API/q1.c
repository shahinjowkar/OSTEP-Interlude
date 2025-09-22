/* QUESTION:
Write a program that calls fork(). Before calling fork(), have the
main process access a variable (e.g., x) and set its value to something (e.g., 100). What value is the variable in the child process?
What happens to the variable when both the child and parent change
the value of x?
*/

/*ANSEWR:

experiment result:
x = 1 in parent process
x = 1  in child process
x = 4  in child process
x = 6 in parent process
x = 7  in child process
x = 11 in parent process
x = 10  in child process
x = 13  in child process
x = 16 in parent process
x = 16  in child process
x = 21 in parent process
x = 19  in child process
x = 26 in parent process
x = 22  in child process
x = 25  in child process
x = 31 in parent process
x = 28  in child process
x = 36 in parent process
x = 41 in parent process
x = 46 in parent process

on experiment result:
1) as observed, pre for a variabvle is set, after fork() the child process has the x variable. in other words, the value is coppied to the child as well
2) post fork x is incremented since child and parent poth go over that section x is incremented in both process
3) the child process increments x by 3 and parent increments x by 4. calue of x is isolated in each process. this is due to how the process is loaed.
the child process has it's own stack , heap and segment of memory
4) neither process is blocking, when one process is sleep the other takes over.
easter egg: 
1 -- try to remove sleep. See if child and parent print in between eachother.
2 -- remove the seep value on for parent process. surprise !! ZOMBIE!
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int
main(int argc, char *argv[]){
    
    int x = 0;
    pid_t id = fork();
    x += 1;
    if ( id < 0 ){
        printf("failed to fork");

    }
    else if( id == 0 ){

        for (int i = 0 ; i <10 ; i++){
            printf("x = %d  in child process\n", x);

            x += 3;
            sleep(3);
        }
    }
    else{
        for (int i = 0 ; i <10 ; i++){
            printf("x = %d in parent process\n", x);
            x += 5;
            sleep(4);

        }
    }
    
}