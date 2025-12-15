#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  char target[] = "abcdefgh";
  int found = 0;
  
  printf("Searching pages...\n");
  
  // Check 1000 pages
  for(int i = 0; i < 1000 && !found; i++) {
    char *p = sbrk(4096);
    
    // Check if this page has the secret at offset 32
    int match = 1;
    for(int j = 0; j < 8; j++) {
      if(p[32 + j] != target[j]) {
        match = 0;
        break;
      }
    }
    
    if(match) {
       write(1, p + 32, 8);
      write(1, "\n", 1);
      found = 1;
    }
  }
  
  if(!found) {
    printf("Secret not found\n");
  }
  
  exit(0);
}