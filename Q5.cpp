#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
#include <cstdlib>

using namespace std;

int main()
{
    int pipefd[2];

    // Create unnamed pipe
    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return 1;
    }

    // Create child process
    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return 1;
    }

    if (pid == 0)
    {
        // Child process
        close(pipefd[1]);  // Close write end

        char buffer[100];

        ssize_t n = read(pipefd[0], buffer, sizeof(buffer) - 1);

        if (n == -1)
        {
            perror("read");
            close(pipefd[0]);
            _exit(1);
        }

        buffer[n] = '\0';

        cout << "Child received: " << buffer << endl;

        close(pipefd[0]);
        _exit(0);
    }
    else
    {
        // Parent process
        close(pipefd[0]);  // Close read end

        const char message[] = "Hello Child";

        if (write(pipefd[1], message, strlen(message)) == -1)
        {
            perror("write");
        }

        close(pipefd[1]);

        wait(NULL);

        cout << "Parent: Child process completed." << endl;
    }

    return 0;
}
