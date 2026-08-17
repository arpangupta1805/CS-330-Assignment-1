/*
Write a program that creates a child process, and then in the child closes standard output (STDOUT_FILENO). What happens if the child calls printf() to print some output after closing the descriptor? 
*/
#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
    pid_t pid = fork();
    if(pid < 0){
        cout << "Fork Failed" << endl;
        return 1;
    }
    else if(pid == 0){
        close(STDOUT_FILENO);
        cout << "Child Process after closing STDOUT" << endl;
    }
    else {
        wait(NULL);
        cout << "Parent Process" << endl;
    }
    return 0;
}