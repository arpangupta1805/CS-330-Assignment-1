/*
Write a program that calls fork(). Before calling fork(), have the main process access a variable (e.g., x) and set its value to something (e.g., 100). What value is the variable in the child process? What happens to the variable when both the child and parent change the value of x?
*/

#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;

int main(){
    int x = 100;
    cout << "Before fork, x = " << x << endl;
    
    pid_t pid = fork();
    if(pid < 0){
        cout << "Fork Failed"<< endl;
        return 1;
    }
    else if(pid == 0){
        cout << "Child Process, x = " << x << endl;
        x = 200;
        cout << "Child Process after changing, x = " << x << endl;
    }
    else if(pid > 0){
        cout << "Parent Process after changing x = " << x << endl;
        x = 300;
        cout << "Parent Process after changing x = " << x << endl;
    }
    return 0;
}