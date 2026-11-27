
#include <stdio.h>
#include <unistd.h>

int main() {
  int id = getpid();
  int res = id & 0xffff;
  printf("id %b \t res %b \n",id, res);
  return 0;
}
