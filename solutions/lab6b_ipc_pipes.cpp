#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>

using namespace std;

int main() {
    // fd[0] = read end, fd[1] = write end
    int fd[2];

    if (pipe(fd) == -1) {
        cerr << "Pipe creation failed.\n";
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Fork failed.\n";
        return 1;
    } 
    else if (pid == 0) {
        // Child Process: Reader
        close(fd[1]); // Close unused write end

        char buffer[100];
        read(fd[0], buffer, sizeof(buffer));
        cout << "[Reader/Child] Read from pipe: \"" << buffer << "\"\n";

        close(fd[0]); // Close read end
        _exit(0);
    } 
    else {
        // Parent Process: Writer
        close(fd[0]); // Close unused read end

        const char* msg = "Hello from Parent via Ordinary Pipe!";
        cout << "[Writer/Parent] Writing to pipe: \"" << msg << "\"\n";
        write(fd[1], msg, strlen(msg) + 1);

        close(fd[1]); // Close write end (sends EOF to reader)
        wait(NULL);   // Wait for child to finish
    }

    return 0;
}
