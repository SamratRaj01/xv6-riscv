#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  // Write secret to 1000 pages
  for(int i = 0; i < 1000; i++) {
    char *p = sbrk(4096);
    
    p[32] = 'a';
    p[33] = 'b';
    p[34] = 'c';
    p[35] = 'd';
    p[36] = 'e';
    p[37] = 'f';
    p[38] = 'g';
    p[39] = 'h';
  }
  
  exit(0);
}