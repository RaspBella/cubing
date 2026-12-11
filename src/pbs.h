#ifndef PBS_H
#define PBS_H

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
  event_count,
};

struct pb {
  const char *single;
  const char *mo3;
  const char *ao5;
};

#endif /* PBS_H */
