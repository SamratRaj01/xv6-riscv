#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  // Write secret to 1000 pages
  for(int i = 0; i < 1000; i++) {
    char *p = sbrk(4096);
    
    if(argc > 1) {
        for(int j = 0; j < 32 && argv[1][j] != '\0'; j++) {
          p[32 + j] = argv[1][j];
        }
      }
  }
  
  exit(0);
}