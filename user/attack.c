#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

#define NPAGES 64

int
main(int argc, char *argv[])
{
  char *mem = sbrk(NPAGES * PGSIZE);
  if (mem == (char*)-1)
    exit(1);

  for (int pg = 0; pg < NPAGES; pg++) {
    char *p = mem + pg * PGSIZE;
    for (int i = 0; i < PGSIZE - 32; i++) {
      if (p[i]=='T'&&p[i+1]=='h'&&p[i+2]=='i'&&p[i+3]=='s'&&
          p[i+4]==' '&&p[i+5]=='m'&&p[i+6]=='a'&&p[i+7]=='y') {
        // printf("MARKER page %d off %d : ", pg, i);
        printf("%s\n", p + i + 16);
      }
    }
  }
  exit(0);
}
