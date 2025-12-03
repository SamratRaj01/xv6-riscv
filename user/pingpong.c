#include "kernel/types.h"
#include "user/user.h"

int
main() {
    int p2c[2];  // parent to child
    int c2p[2];  // child to parent
    char buf[1];

    pipe(p2c);
    pipe(c2p);

    if (fork() == 0) {
        // Child
        read(p2c[0], buf, 1);
        printf("received ping \n");
        write(c2p[1], buf, 1);
        exit(0);
    } else {
        // Parent
        write(p2c[1], "x", 1);
        read(c2p[0], buf, 1);
        printf("received pong\n");
        exit(0);
    }
}
