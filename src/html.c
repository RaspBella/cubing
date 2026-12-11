#include <stdio.h>
#include <string.h>
#include "helpers.h"
#include "pbs.h"

#define OPEN "<!DOCTYPE html><html lang=\"en\">"
#define TITLE(TITLE) "<title>"TITLE"</title>"
#define HEAD(TITLE) "<head>" \
    TITLE \
    "<link rel=\"stylesheet\" href=\"/main.css\">" \
    "<meta charset=\"UTF-8\">" \
    "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">" \
    "<link rel=\"apple-touch-icon\" sizes=\"180x180\" href=\"/favicon/apple-touch-icon.png\">" \
    "<link rel=\"icon\" type=\"image/png\" sizes=\"32x32\" href=\"/favicon/favicon-32x32.png\">" \
    "<link rel=\"icon\" type=\"image/png\" sizes=\"16x16\" href=\"/favicon/favicon-16x16.png\">" \
    "<link rel=\"manifest\" href=\"/favicon/site.webmanifest\">" \
    "</head>"

#define COMP_FMT "https://worldcubeassociation.org/competitions/%s"

static void pbs_page(void) {
  extern const struct pb *pbs[event_count];
  extern const char *event_names[event_count];

  FILE *fp = die_on_error_fopen("docs/pbs/index.html", "w");

  fprintf(
    fp,
    OPEN HEAD(TITLE("pbs - cubing - RaspBella"))
    "<body><ul class=\"sidenav\">"
    "<li><a href=\"/\">home</a></li>"
    "<li><a href=\"/db\">db</a></li>"
    "<li><a class=\"active\" href=\"/pbs\">pbs</a></li>"
    "<li><a href=\"/comps\">comps</a></li>"
    "<li><a href=\"/upcoming-comps?2018CAMP17\">upcoming comps</a></li>"
    "<li><a href=\"/bld\">blind info</a></li>"
    "</ul><div class=\"content\">"
    "<h1>Cubing PB's<h1>"
    "<table><tr>"
    "<th>Event</th>"
    "<th>Single</th>"
    "<th>Mean</th>"
    "<th>Average</th></tr>"
  );

  for (int i = 0; i < event_count; ++i) {
    fprintf(fp, "<tr><td>%s</td><td>%s</td>", event_names[i], pbs[i]->single);

    pbs[i]->mo3 ? fprintf(fp, "<td>%s</td>", pbs[i]->mo3) : fprintf(fp, "<td style=\"background-color:black;\"></td>");
    pbs[i]->ao5 ? fprintf(fp, "<td>%s</td>", pbs[i]->ao5) : fprintf(fp, "<td style=\"background-color:black;\"></td>");

    fprintf(fp, "</tr>");
  }

  fprintf(fp, "</table></div></body></html>");

  fclose(fp);
}

static void set_year(char year[4], const char *id) {
  size_t len = strlen(id);

  for (int i = 0; i < 4; ++i) {
    year[i] = id[len - 4 + i];
  }
}

static int new_year(const char year[4], const char *id) {
  size_t len = strlen(id);

  for (int i = 0; i < 4; ++i) {
    if (year[i] != id[len - 4 + i]) {
      return 1;
    }
  }

  return 0;
}

static void comps_page(void) {
  extern const char *comps[][2];
  extern const size_t comp_count;

  FILE *fp = die_on_error_fopen("docs/comps/index.html", "w");

  fprintf(
    fp,
    OPEN HEAD(TITLE("comps - cubing - RaspBella"))
    "<body><ul class=\"sidenav\">"
    "<li><a href=\"/\">home</a></li>"
    "<li><a href=\"/db\">db</a></li>"
    "<li><a href=\"/pbs\">pbs</a></li>"
    "<li><a class=\"active\" href=\"/comps\">comps</a></li>"
    "<li><a href=\"/upcoming-comps?2018CAMP17\">upcoming comps</a></li>"
    "<li><a href=\"/bld\">blind info</a></li>"
    "</ul><div class=\"content\">"
    "<h1>Cubing PB's<h1>"
    "<table><tr>"
    "<th>#</th>"
    "<th>ID</th>"
    "<th>Info</th></tr>"
  );

  char year[4];
  size_t count = 0;

  set_year(year, comps[0][0]);

  for (size_t i = 0; i < comp_count; ++i) {
    if (new_year(year, comps[i][0])) {
      fprintf(fp, "<tr><td colspan=\"3\">%.4s: %zu/%zu</td></tr>", year, count, i);

      set_year(year, comps[i][0]);

      count = 0;
    }

    fprintf(
      fp,
      "<tr><td>%zu</td>"
      "<td><a href=\""COMP_FMT"\">%s</a></td>",
      i + 1,
      comps[i][0], comps[i][0]
    );

    comps[i][1] ? fprintf(fp, "<td>%s</td></tr>", comps[i][1]) : fprintf(fp, "<td style=\"background-color:black;\"></td></tr>");

    count++;
  }

  fprintf(fp, "<tr><td colspan=\"3\">%.4s: %zu/%zu</td></tr>", year, count, comp_count);

  fprintf(fp, "</table></div></body></html>");

  fclose(fp);
}

void write_html(void) {
  die_on_error_fork() ? pbs_page() : comps_page();
}
