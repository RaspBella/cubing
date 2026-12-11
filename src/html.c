#include <stdio.h>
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

static void pbs_page(void) {
  extern const struct pb *pbs[event_count];
  extern const char *event_names[event_count];

  FILE *fp = die_on_error_fopen("docs/pbs/index.html", "w");

  fprintf(
    fp,
    OPEN HEAD(TITLE("pbs - cubing - RaspBella"))
    "<body><ul class=\"sidenav\">"
    "<li><a href=\"/\">home</a></li>"
    "<li><a class=\"active\" href=\"/pbs\">pbs</a></li>"
    "<li><a href=\"https://worldcubeassociation.org/persons/2018CAMP17\">wca</a></li>"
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

static void comps_page(void) {
}

void write_html(void) {
  die_on_error_fork() ? pbs_page() : comps_page();
}
