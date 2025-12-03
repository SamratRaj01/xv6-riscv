#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int p[2];
    pipe(p);

    int pid = fork();
    if (pid == 0) {
        // CHILD: process numbers through pipeline stages

        int left_read = p[0];
        close(p[1]);  // child doesn't write to the first pipe

        while (1) {
            int prime;
            if (read(left_read, &prime, sizeof(prime)) == 0) {
                close(left_read);
                exit(0);
            }

            printf("prime %d\n", prime);

            // create next pipe
            int next[2];
            pipe(next);

            int cpid = fork();
            if (cpid == 0) {
                // Next stage: replace left_read and continue the loop
                close(next[1]);
                close(left_read);
                left_read = next[0];
                continue;        // DO NOT CALL ANY FUNCTION → NO RECURSION
            }

            // parent stage: filter numbers
            close(next[0]);

            int num;
            while (read(left_read, &num, sizeof(num)) != 0) {
                if (num % prime != 0) {
                    write(next[1], &num, sizeof(num));
                }
            }

            close(next[1]);
            close(left_read);

            wait(0);
            exit(0);
        }

    } else {
        // PARENT: feed numbers 2..299 into pipeline
        close(p[0]);

        for (int i = 2; i < 300; i++) {
            write(p[1], &i, sizeof(i));
        }

        close(p[1]);
        wait(0);
    }

    exit(0);
}
