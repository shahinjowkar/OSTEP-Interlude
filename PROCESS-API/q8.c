
/* QUESTION:
Write a program that creates two children, and connects the standard output of one to the standard input of the other, using the
pipe() system call.
A Little touch: instead of halfDuplex implement → full-duplex pipe pair
*/


/*ANSEWR:
I(10588) recieved the msg -->(this msg is sent from 10587)
I(10587) have recieve the special msg -->(this special msg is sent from 10588)
PIPE TERMInated

SIDE NOTE:
it is veruy important to closxe the read and write fd of the pipe properly in the process that does not use them.
pipe is an internal kernal data structure. which means it has it's onwn properties!

one of it's many properties is read/write counter. it keeps count of how many process are reading and writing to the pipe
if the proseess does not properly close the fd when it is not used! it will result in breakign things , hangs and locks!1
*/




#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

int
main(int argc, char *argv[]){
    int fd1[2]; int fd2[2];
    if( pipe(fd1) < 0|| pipe(fd2) < 0){printf("failed to make pipese");}

    for(int i = 0;i<2;i++){
        pid_t id = fork();
        if(id<0){printf("failed to fork]n");exit(1);}
        if(id==0){
            if(i==0){
                //write -> pipe1 
                //read -> pipe2
                close(fd1[0]);
                close(fd2[1]);
                char ping[100];
                int len = snprintf(ping,sizeof(ping),"this msg is sent from %d", getpid());
                write(fd1[1],ping, sizeof(ping));
                char echo[100];
                read(fd2[0],echo,sizeof(echo));
                printf("I(%d) have recieve the special msg -->(%s)\n",getpid(), echo);
                close(fd1[1]); close(fd2[0]);


            }
            else{
                //write -> pipe2 
                //read -> pipe1
                close(fd1[1]); close(fd2[0]);
                char ping[100];
                int len = snprintf(ping, sizeof(ping), "this special msg is sent from %d", getpid());
                write(fd2[1],ping, len);
                char echo[100];
                ssize_t n = read(fd1[0],echo,sizeof(echo));
                printf("I(%d) recieved the msg -->(%s)\n",getpid(), echo);
                close(fd1[0]); close(fd2[1]);

            }
            exit(0);
        }
    }
    wait(NULL);
    wait(NULL);
    printf("PIPE TERMInated\n");
}
