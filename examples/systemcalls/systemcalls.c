#include "systemcalls.h"
#include <stdbool.h>
#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
/**
 * @param cmd the command to execute with system()
 * @return true if the command in @param cmd was executed
 *   successfully using the system() call, false if an error occurred,
 *   either in invocation of the system() call, or if a non-zero return
 *   value was returned by the command issued in @param cmd.
*/
bool do_system(const char *cmd)
{

   /// Check for NULL command pointer
    if (cmd == NULL) {
        return false;
    }

    int ret = system(cmd);

    // system() returns -1 if the system call or child process creation failed
    if (ret == -1) {
        return false;
    }

    // WIFEXITED checks if child terminated normally
    // WEXITSTATUS checks if the command returned exit code 0
    if (WIFEXITED(ret) && WEXITSTATUS(ret) == 0) {
        return true;
    }

    return false;
}

/**
* @param count -The numbers of variables passed to the function. The variables are command to execute.
*   followed by arguments to pass to the command
*   Since exec() does not perform path expansion, the command to execute needs
*   to be an absolute path.
* @param ... - A list of 1 or more arguments after the @param count argument.
*   The first is always the full path to the command to execute with execv()
*   The remaining arguments are a list of arguments to pass to the command in execv()
* @return true if the command @param ... with arguments @param arguments were executed successfully
*   using the execv() call, false if an error occurred, either in invocation of the
*   fork, waitpid, or execv() command, or if a non-zero return value was returned
*   by the command issued in @param arguments with the specified arguments.
*/

bool do_exec(int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count + 1];
    int i;
    for(i = 0; i < count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;

    // Clean up va_list
    va_end(args);

    // 1. Fork a new child process
    pid_t pid = fork();

    if (pid == -1) {
        // Fork failed
        return false;
    } else if (pid == 0) {
        // 2. Child Process: Execute the command
        // command[0] is the binary path, command is the NULL-terminated argument array
        execv(command[0], command);

        // If execv returns, it means an error occurred (e.g., file not found, permission denied)
        exit(EXIT_FAILURE);
    }

    // 3. Parent Process: Wait for the specific child process to terminate
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        // waitpid failed
        return false;
    }

    // 4. Verify the child exited normally and returned exit code 0
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return true;
    }

    return false;
}

/**
* @param outputfile - The full path to the file to write with command output.
*   This file will be closed at completion of the function call.
* All other parameters, see do_exec above
*/
bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    for(i=0; i<count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;
    // this line is to avoid a compile warning before your implementation is complete
    // and may be removed
    command[count] = command[count];



    va_end(args);
    // 1. Fork a child process
    pid_t pid = fork();

    if (pid == -1) {
        // Fork failed
        return false;
    } else if (pid == 0) {
        // 2. Child Process: Open/create the target output file
        // O_WRONLY: Write-only access
        // O_CREAT:  Create the file if it does not exist
        // O_TRUNC:  Truncate existing content to zero length
        // 0644:     File permissions (rw-r--r--)
        int fd = open(outputfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            exit(EXIT_FAILURE);
        }

        // 3. Redirect standard output (file descriptor 1) to fd
        // dup2 closes stdout (1) and points descriptor 1 to the file referenced by fd
        if (dup2(fd, STDOUT_FILENO) < 0) {
            close(fd);
            exit(EXIT_FAILURE);
        }

        // 4. Close the original file descriptor now that stdout references it
        close(fd);

        // 5. Execute the command
        execv(command[0], command);

        // If execv returns, an error occurred
        exit(EXIT_FAILURE);
    }

    // 6. Parent Process: Wait for the child to terminate
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        return false;
    }

    // 7. Verify normal termination with exit code 0
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return true;
    }

    return false;
    return true;
}
