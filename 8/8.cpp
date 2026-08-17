/*
Write a program that creates two children, and connects the standard output of one to the standard input of the other, using the pipe() system call.
*/

#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main(){
    int pipefd[2];
    if(pipe(pipefd) < 0){
        cout << "Pipe creation failed" << endl;
        return 1;
    }
    
    pid_t pid1 = fork();
    if(pid1 < 0){
        cout << "Fork failed" << endl;
        return 1;
    }
    else if(pid1 == 0){
        close(pipefd[0]);
        cout << "Child 1 writing to pipe" << endl;
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        execl("/bin/ls", "ls", NULL);
        cout << "execl failed" << endl;
    }
    
    pid_t pid2 = fork();
    if(pid2 < 0){
        cout << "Fork failed" << endl;
        return 1;
    }
    else if(pid2 == 0){
        close(pipefd[1]);
        cout << "Child 2 reading from pipe" << endl;
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        execl("/bin/cat", "cat", NULL);
        cout << "execl failed" << endl;
    }
    
    close(pipefd[0]);
    close(pipefd[1]);
    
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    
    return 0;
}