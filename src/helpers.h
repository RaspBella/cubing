#ifndef HELPERS_H
#define HELPERS_H

#include <stdio.h>
#include <sys/types.h>

pid_t die_on_error_fork(void);
FILE *die_on_error_fopen(const char *path, const char *mode);

#endif /* HELPERS_H */
