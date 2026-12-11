#include <stdio.h>
#include "helpers.h"
#include "pbs.h"

static void pb_json(FILE *fp, const char *event_name, const struct pb *pb) {
  fprintf(fp, "\"%s\":", event_name);

  if (pb->single && !pb->mo3 && !pb->ao5) {
    fprintf(fp, "\"%s\"", pb->single);
  }

  else {
    fprintf(fp, "{\"single\":\"%s\",", pb->single);

    if (pb->mo3) {
      fprintf(fp, "\"mo3\":\"%s\"", pb->mo3);
    }

    if (pb->ao5) {
      fprintf(fp, "\"ao5\":\"%s\"", pb->ao5);
    }

    fprintf(fp, "}");
  }
}

static void pbs_json(void) {
  extern const struct pb *pbs[event_count];
  extern const char *event_names[event_count];

  FILE *fp = die_on_error_fopen("docs/db/pbs/index.json", "w");

  fprintf(fp, "{");

  pb_json(fp, event_names[0], pbs[0]);

  for (int i = 1; i < event_count; ++i) {
    fprintf(fp, ",");

    pb_json(fp, event_names[i], pbs[i]);
  }

  fprintf(fp, "}");

  fclose(fp);
}

static void comp_json(FILE *fp, const char *comp[2]) {
  fprintf(fp, "\"%s\":", comp[0]);

  comp[1] ? fprintf(fp, "\"%s\"", comp[1]) : fprintf(fp, "null");
}

static void comps_json(void) {
  extern const char *comps[][2];
  extern const size_t comp_count;

  FILE *fp = die_on_error_fopen("docs/db/comps/index.json", "w");

  fprintf(fp, "{");

  comp_json(fp, comps[0]);

  for (size_t i = 1; i < comp_count; ++i) {
    fprintf(fp, ",");

    comp_json(fp, comps[i]);
  }

  fprintf(fp, "}");

  fclose(fp);
}

void write_json(void) {
  die_on_error_fork() ? pbs_json() : comps_json();
}
