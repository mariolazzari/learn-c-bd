#include "checklist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  int count = 0;
  char line[256];

  while (fgets(line, sizeof line, stdin) != NULL) {
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }
    count++;
    print_step(count, line);
  }

  if (count == 0) {
    fprintf(stderr, "No launch steps\n");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
