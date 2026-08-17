#include <bits/stdc++.h>
#include <cstddef>
#include <unistd.h>

using namespace std;

int main(){
    pid_t pid = fork();
    if(pid < 0){
        cout << "Fork Failed" << endl;
        return 1;
    }
    else if(pid == 0){
        cout << "Child Process" << endl;
    }
    else {
        wait(NULL);
        cout << "Parent Process" << endl;
    }
    return 0;
}