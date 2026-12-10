#ifndef PBS_H
#define PBS_H

#include "mbld.h"
#include "fm.h"

enum event {
  event_2x2,
  event_3x3,
  event_4x4,
  event_5x5,
  event_6x6,
  event_7x7,
  event_3bld,
  event_4bld,
  event_5bld,
  event_mbld,
  event_fm,
  event_oh,
  event_clock,
  event_mega,
  event_pyra,
  event_skewb,
  event_sq1,
};

struct single_mean {
  const char *single;
  const char *mean;
};

struct single_average {
  const char *single;
  const char *average;
};

struct pb {
  enum event event;
  union {
    struct single_average pb_2x2;
    struct single_average pb_3x3;
    struct single_average pb_4x4;
    struct single_average pb_5x5;
    struct single_mean pb_6x6;
    struct single_mean pb_7x7;
    struct single_average pb_3bld;
    struct single_mean pb_4bld;
    struct single_mean pb_5bld;
    struct mbld pb_mbld;
    struct fm pb_fm;
    struct single_average pb_oh;
    struct single_average pb_clock;
    struct single_average pb_mega;
    struct single_average pb_pyra;
    struct single_average pb_skewb;
    struct single_average pb_sq1;
  };
};

#endif /* PBS_H */
