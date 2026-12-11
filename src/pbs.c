#include <stddef.h>
#include "pbs.h"

extern const struct pb pb_2x2;
extern const struct pb pb_3x3;
extern const struct pb pb_4x4;
extern const struct pb pb_5x5;
extern const struct pb pb_6x6;
extern const struct pb pb_7x7;
extern const struct pb pb_3bld;
extern const struct pb pb_4bld;
extern const struct pb pb_5bld;
extern const struct pb pb_mbld;
extern const struct pb pb_oh;
extern const struct pb pb_sq1;
extern const struct pb pb_pyra;
extern const struct pb pb_skewb;
extern const struct pb pb_mega;
extern const struct pb pb_clock;
extern const struct pb pb_fm;

const struct pb *pbs[event_count] = {
  [event_2x2] = &pb_2x2,
  [event_3x3] = &pb_3x3,
  [event_4x4] = &pb_4x4,
  [event_5x5] = &pb_5x5,
  [event_6x6] = &pb_6x6,
  [event_7x7] = &pb_7x7,
  [event_3bld] = &pb_3bld,
  [event_4bld] = &pb_4bld,
  [event_5bld] = &pb_5bld,
  [event_mbld] = &pb_mbld,
  [event_oh] = &pb_oh,
  [event_sq1] = &pb_sq1,
  [event_pyra] = &pb_pyra,
  [event_skewb] = &pb_skewb,
  [event_mega] = &pb_mega,
  [event_clock] = &pb_clock,
  [event_fm] = &pb_fm,
};

const char *event_names[event_count] = {
  [event_2x2] = "2x2",
  [event_3x3] = "3x3",
  [event_4x4] = "4x4",
  [event_5x5] = "5x5",
  [event_6x6] = "6x6",
  [event_7x7] = "7x7",
  [event_3bld] = "3x3 Blindfolded",
  [event_4bld] = "4x4 Blindfolded",
  [event_5bld] = "5x5 Blindfolded",
  [event_mbld] = "Multiple Cubes Blindfolded",
  [event_oh] = "3x3 One Handed",
  [event_sq1] = "Square-1",
  [event_pyra] = "Pyraminx",
  [event_skewb] = "Skewb",
  [event_mega] = "Megaminx",
  [event_clock] = "Clock",
  [event_fm] = "Fewest Moves",
};
