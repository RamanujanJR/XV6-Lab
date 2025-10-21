#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
  int p2c[2]; // parent to child
  int c2p[2]; // child to parent
  pipe(p2c);
  pipe(c2p);
  int pid = fork();

  if (pid < 0) {
    fprintf(2, "fork failed\n");
    exit(1);
  }

  if (pid == 0) { // child
    close(p2c[1]);
    close(c2p[0]);
    char buf[1];
    if (read(p2c[0], buf, 1) != 1) {
      fprintf(2, "child: failed to read from parent\n");
      exit(1);
    }
    printf("%d: received ping\n", getpid());
    if (write(c2p[1], buf, 1) != 1) {
      fprintf(2, "child: failed to write to parent\n");
      exit(1);
    }
    close(p2c[0]);
    close(c2p[1]);
    exit(0);
  }
  
  else { // parent
    close(p2c[0]);
    close(c2p[1]);
    char byte_to_send = 'x';
    char received_byte[1];
    if (write(p2c[1], &byte_to_send, 1) != 1) {
      fprintf(2, "parent: failed to write to child\n");
      exit(1);
    }
    if (read(c2p[0], received_byte, 1) != 1) {
      fprintf(2, "parent: failed to read from child\n");
      exit(1);
    }
    printf("%d: received pong\n", getpid());
    wait(0);
    close(p2c[1]);
    close(c2p[0]);
    exit(0);
  }
}