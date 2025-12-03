#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 2){
    fprintf(2, "Usage: sleep <ticks>\n");
    exit(1);
  }

  int ticks = atoi(argv[1]);   // convert string argument to integer
  if(ticks < 0){
    fprintf(2, "sleep: invalid argument\n");
    exit(1);
  }
  
  fprintf(1,"sleeping\n");
  pause(ticks);   // call the system call
  fprintf(1,"awake\n");
  exit(0);
}

