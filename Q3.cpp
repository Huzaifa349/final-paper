
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <cstdio>

using namespace std;

int main()
{
    char name[100];
    char regNo[50];

    cout << "====================================\n";
    cout << "       STUDENT FILE MANAGEMENT\n";
    cout << "====================================\n";

    // Get student information
    cout << "Enter student name: ";
    cin.getline(name, sizeof(name));

    cout << "Enter registration number: ";
    cin.getline(regNo, sizeof(regNo));

    if (!cin)
    {
        cerr << "Input error or input too long.\n";
        return 1;
    }

    // Open file for appending; create if absent
    int fd = open("students.txt",
                  O_WRONLY | O_CREAT | O_APPEND,
                  0644);

    if (fd == -1)
    {
        perror("Error opening file");
        return 1;
    }

    // Prepare student record
    char record[200];

    int length = snprintf(record, sizeof(record),
                          "Name: %s, Registration: %s\n",
                          name, regNo);

    if (length < 0 || length >= (int)sizeof(record))
    {
        cerr << "Record is too long.\n";
        close(fd);
        return 1;
    }

    // Write complete record (handles partial writes)
    ssize_t written = 0;

    while (written < length)
    {
        ssize_t n = write(fd, record + written,
                          length - written);

        if (n == -1 && errno == EINTR)
            continue;

        if (n == -1)
        {
            perror("Error writing file");
            close(fd);
            return 1;
        }

        if (n == 0)
        {
            cerr << "Write made no progress.\n";
            close(fd);
            return 1;
        }

        written += n;
    }

    cout << "\nRecord successfully appended!\n";

    // Close after writing
    if (close(fd) == -1)
    {
        perror("Error closing file");
        return 1;
    }

    // Reopen file in read-only mode
    fd = open("students.txt", O_RDONLY);

    if (fd == -1)
    {
        perror("Error reopening file");
        return 1;
    }

    cout << "\n========== ALL STUDENT RECORDS ==========\n";

    char buffer[128];
    ssize_t bytesRead;
    long long totalBytes = 0;

    // Read and display all records
    while (true)
    {
        bytesRead = read(fd, buffer, sizeof(buffer));

        if (bytesRead == -1 && errno == EINTR)
            continue;

        if (bytesRead == -1)
        {
            perror("Error reading file");
            close(fd);
            return 1;
        }

        if (bytesRead == 0)
            break; // End of file

        cout.write(buffer, bytesRead);
        totalBytes += bytesRead;
    }

    cout << "\n========================================\n";
    cout << "Total bytes read: " << totalBytes << endl;

    // Close after reading
    if (close(fd) == -1)
    {
        perror("Error closing file");
        return 1;
    }

    return 0;
}
