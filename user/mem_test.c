#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid = getpid();

  printf("Memory Test Started\n");
  printf("Process ID: %d\n", pid);

  printf("\nAllocating 4096 bytes...\n");
  if (sbrk(4096) == (char *)-1) {
    printf("Memory allocation failed\n");
    exit(1);
  }
  printf("Peak Memory: %d bytes\n", getmemsize(pid));

  printf("\nAllocating another 8192 bytes...\n");
  if (sbrk(8192) == (char *)-1) {
    printf("Memory allocation failed\n");
    exit(1);
  }
  printf("Peak Memory: %d bytes\n", getmemsize(pid));

  printf("\nReducing memory by 4096 bytes...\n");
  sbrk(-4096);
  printf("Peak Memory after reduction: %d bytes\n", getmemsize(pid));

  printf("\nMemory Test Completed\n");
  exit(0);
}
