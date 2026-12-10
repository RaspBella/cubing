#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

pid_t die_on_error_fork(void) {
  pid_t p = fork();

  if (p < 0) {
    perror("Fork failed");

    exit(EXIT_FAILURE);
  }

  return p;
}

FILE *die_on_error_fopen(const char *path, const char *mode) {
  FILE *fp = fopen(path, mode);

  if (!fp) {
    fprintf(stderr, "Couldn't open: %s\n", path);

    exit(EXIT_FAILURE);
  }

  return fp;
}
