/* Write a program that opens a file (with the open() system call) and then calls fork() to create a new process. Can both the child and parent access the file descriptor returned by open()? What happens when they are writing to the file concurrently, i.e., at the same time? */
#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

using namespace std;

int main() {
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {
        cerr << "Failed to open file" << endl;
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Fork failed" << endl;
        close(fd);
        return 1;
    }

    if (pid == 0) {
        cout << "Child Process (PID: " << getpid() << ")" << endl;
        string childMsg = "Child writing to file\n";
        if (write(fd, childMsg.c_str(), childMsg.size()) == -1) {
            cerr << "Child: write failed" << endl;
        }
    }
    else {
        cout << "Parent Process (PID: " << getpid() << ")" << endl;
        string parentMsg = "Parent writing to file\n";
        if (write(fd, parentMsg.c_str(), parentMsg.size()) == -1) {
            cerr << "Parent: write failed" << endl;
        }
    }

    if(close(fd) < 0){
        cerr << "Failed to close file" << endl;
        return 1;
    }
    
    return 0;
}