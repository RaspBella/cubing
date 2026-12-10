#ifndef FM_H
#define FM_H

#include <stdint.h>

struct fm {
  uint8_t single;
  struct {
    uint8_t whole;
    uint8_t part;
  } mean;
};

#endif /* FM_H */
