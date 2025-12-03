#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(2, "Usage: xargs command [args...]\n");
        exit(1);
    }

    // The command we want to run
    char *cmd = argv[1];

    // Store the initial arguments (everything after the command name)
    char *args[MAXARG];
    int base = 0;

    for (int i = 1; i < argc; i++) {
        args[base++] = argv[i];
    }

    // Buffer to store each input line
    char line[1024];
    int n = 0;
    char c;

    // Read from standard input one character at a time
    while (read(0, &c, 1) == 1) {

        // End of a line
        if (c == '\n') {
            line[n] = 0;        // Null-terminate the string

            // Add the input line as the last argument
            args[base] = line;
            args[base + 1] = 0; // Mark end of argv list

            // Fork and run the command
            int pid = fork();
            if (pid == 0) {
                exec(cmd, args);
                fprintf(2, "xargs: exec failed\n");
                exit(1);
            }

            wait(0);   // Parent waits
            n = 0;     // Reset buffer for next line
        }
        else {
            // Still reading a line
            if (n < sizeof(line) - 1) {
                line[n++] = c;
            }
        }
    }

    exit(0);
}
