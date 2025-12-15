#include "user.h"

int
main(int argc, char *argv[])
{
    if(argc < 3){
        printf("Usage: trace <mask> <program> [args]\n");
        exit(1);
    }

    int mask = atoi(argv[1]);
    trace(mask);              // enable tracing for this process
    exec(argv[2], &argv[2]);  // execute the program with arguments

    printf("exec failed\n");
    exit(1);
}
