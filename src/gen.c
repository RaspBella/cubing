#include "helpers.h"

void write_html(void);
void write_json(void);

int main(void) {
  die_on_error_fork() ? write_html() : write_json();
}
