#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    // Setup syslog logging using LOG_USER facility
    openlog("writer", LOG_PID | LOG_CONS, LOG_USER);

    // Validate argument count (expects program name, writefile, writestr)
    if (argc != 3)
    {
        syslog(LOG_ERR, "Invalid number of arguments. Expected 2 arguments: <writefile> <writestr>, received: %d", argc - 1);
        fprintf(stderr, "Error: Invalid number of arguments.\nUsage: %s <writefile> <writestr>\n", argv[0]);
        closelog();
        return 1;
    }

    const char *writefile = argv[1];
    const char *writestr = argv[2];

    // Log the write attempt at LOG_DEBUG level
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    // Open the file with O_WRONLY, O_CREAT, O_TRUNC (permissions: 0644 -> rw-r--r--)
    int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1)
    {
        syslog(LOG_ERR, "Failed to open/create file %s: %s", writefile, strerror(errno));
        perror("Error opening file");
        closelog();
        return 1;
    }

    // Write the string to the file
    size_t len = strlen(writestr);
    ssize_t bytes_written = write(fd, writestr, len);

    if (bytes_written == -1)
    {
        syslog(LOG_ERR, "Failed to write to file %s: %s", writefile, strerror(errno));
        perror("Error writing to file");
        close(fd);
        closelog();
        return 1;
    }
    else if ((size_t)bytes_written < len)
    {
        syslog(LOG_ERR, "Incomplete write to file %s. Expected %zu bytes, wrote %zd bytes", writefile, len, bytes_written);
        close(fd);
        closelog();
        return 1;
    }

    // Close the file descriptor
    if (close(fd) == -1)
    {
        syslog(LOG_ERR, "Failed to close file %s: %s", writefile, strerror(errno));
        perror("Error closing file");
        closelog();
        return 1;
    }

    closelog();
    return 0;
}
