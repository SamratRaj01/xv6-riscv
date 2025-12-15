#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  // Allocate pages until we reach page 27
  for(int i = 0; i < 28; i++) {
    char *p = sbrk(4096);
    
    if(i == 27) {
      // Read 4 bytes from offset 32
      write(2, p + 32, 32);
      write(1, "\n", 1);
      break;
    }
  }
  
  exit(0);
}