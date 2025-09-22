/* QUESTION:
Write a program that opens a file (with the open() system call)
and then calls fork() to create a new process. Can both the child
and parent access the file descriptor returned by open()? What
happens when they are writing to the file concurrently, i.e., at the
same time?
*/

/*ANSEWR:

experiment result:
q2out.txt

on experiment result:
1) when forked() --> fdtable inherited to the child --> pointing to the same fd object in the kernal
2) sharing same open file metadata including: fileOffset
result: as we move around offSet it's move for all procceses + race condition. depending who get's in first and move the offset!
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>

int
main(int argc, char *argv[]){
    int counter = 0;
    int fd = open("q2out.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRWXU);
    if(fd < 0){
        printf("open failed");
        exit(1);
    }
    pid_t id = fork();
    if(id < 0){
        printf("fork faikled.\n");
        exit(1);
    }
    else if(id == 0 ){


        for(int i = 0 ; i< 100; i++){

            char buff[128];
            int len = snprintf(buff, sizeof(buff), "this is line(%d) written by child\n", counter);
            ssize_t wr = write(fd, &buff[0], len);
            counter += 1;
            
        }
    }   
    else{
        for(int i = 0; i<100; i++){
            char buff[128];
            int len = snprintf(buff, sizeof(buff), "this is a line(%d) written by parent\n", counter);
            ssize_t wr = write(fd,buff,len);
            counter +=1;
        }
    }


}
