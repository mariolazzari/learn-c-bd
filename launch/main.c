#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Spacecraft {
  int launch_id;
  int fuel;
} spacecraft_t;

int main(int argc, char *argv[]) {
  if (argc >= 2 && strcmp(argv[1], "-h") == 0) {
    printf("launch - just ask Egon how it works\n");
    return EXIT_SUCCESS;
  }

  FILE *input = stdin;

  if (argc >= 2) {
    input = fopen(argv[1], "r");
    if (input == NULL) {
      perror("Opening input");
      return EXIT_FAILURE;
    }
  }

  int launch_ids[] = {12, 17, 23, 31, 42};
  spacecraft_t spacecraft[] = {{12, 80}, {17, 90}, {23, 70}};
  size_t launch_length = sizeof(launch_ids);
  size_t spacecraft_length = sizeof(spacecraft);

  // Read steps from stdin, numbering them starting at 1
  char line[1024];
  int step = 1;
  while (fgets(line, sizeof(line), input)) {
    printf("%d. %s", step, line);
    step++;
  }
  int count = step - 1;

  if (ferror(input)) {
    perror("Reading input");
    if (input != stdin) {
      fclose(input);
    }
    return EXIT_FAILURE;
  }

  if (input != stdin) {
    fclose(input);
  }

  // don't touch below this line
  printf("Launch IDs: %zu\n", launch_length);
  printf("Spacecraft: %zu\n", spacecraft_length);

  if (count == 0) {
    printf("No launch steps\n");
    return EXIT_FAILURE;
  }

  if (argc >= 3) {
    FILE *report = fopen(argv[2], "w");
    if (report == NULL) {
      perror("Opening report");
      return EXIT_FAILURE;
    }
    fprintf(report, "%d steps ready for launch\n", count);
    if (fclose(report) == EOF) {
      perror("Saving report");
      return EXIT_FAILURE;
    }
  }

  return EXIT_SUCCESS;
}
