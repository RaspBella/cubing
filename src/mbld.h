#ifndef MBLD_H
#define MBLD_H

#include <stdint.h>

struct mbld {
  uint8_t solved;
  uint8_t attempted;
  const char *time;
};

#endif /* MBLD_H */
