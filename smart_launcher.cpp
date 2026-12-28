
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cerrno>
#include <cstring>
#include <cstdlib>

using namespace std;

int main()
{
    int choice;

    cout << "\n====================================\n";
    cout << "       SMART COMMAND LAUNCHER\n";
    cout << "====================================\n";

    cout << "1. List files and directories (ls -l)\n";
    cout << "2. Show current date and time (date)\n";
    cout << "------------------------------------\n";
    cout << "Enter your choice: ";

    if (!(cin >> choice))
    {
        cerr << "Invalid input! Please enter a number.\n";
        return 1;
    }

    if (choice != 1 && choice != 2)
    {
        cerr << "Invalid selection! Choose 1 or 2.\n";
        return 1;
    }

    cout << "\n[MAIN] Creating a child process...\n";

    pid_t childPID = fork();

    // Handle fork failure
    if (childPID < 0)
    {
        cerr << "Process creation failed: "
             << strerror(errno) << endl;
        return 1;
    }

    // Child process
    if (childPID == 0)
    {
        cout << "\n[CHILD] I am the child process.\n";
        cout << "[CHILD] My PID: " << getpid() << endl;

        char *arguments[3];

        if (choice == 1)
        {
            arguments[0] = (char*)"ls";
            arguments[1] = (char*)"-l";
            arguments[2] = nullptr;

            cout << "[CHILD] Starting file listing...\n";
            execvp("ls", arguments);
        }
        else
        {
            arguments[0] = (char*)"date";
            arguments[1] = nullptr;

            cout << "[CHILD] Starting date command...\n";
            execvp("date", arguments);
        }

        // Reached only if execvp fails
        cerr << "[CHILD] Command execution failed: "
             << strerror(errno) << endl;

        _exit(127);
    }

    // Parent process
    else
    {
        cout << "\n[PARENT] Child created successfully.\n";
        cout << "[PARENT] Child PID: " << childPID << endl;
        cout << "[PARENT] Waiting for child...\n";

        int status;
        pid_t result;

        do
        {
            result = wait(&status);
        }
        while (result == -1 && errno == EINTR);

        if (result == -1)
        {
            cerr << "[PARENT] Waiting failed: "
                 << strerror(errno) << endl;
            return 1;
        }

        cout << "\n====================================\n";
        cout << "         EXECUTION SUMMARY\n";
        cout << "====================================\n";

        if (WIFEXITED(status))
        {
            cout << "Child finished normally.\n";
            cout << "Exit code: "
                 << WEXITSTATUS(status) << endl;
        }
        else if (WIFSIGNALED(status))
        {
            cout << "Child terminated by signal: "
                 << WTERMSIG(status) << endl;
        }

        cout << "[PARENT] Execution completed.\n";
    }

    return 0;
}
