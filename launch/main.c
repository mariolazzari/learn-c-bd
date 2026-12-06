#include "checklist.h"
#include <stdio.h>

int main(void) {
  const char *steps[] = {"Fuel the rocket", "Board the crew",
                         "Start the countdown"};
  int count = 3;
  for (int i = 0; i < count; i++) {
    print_step(i + 1, steps[i]);
  }
  return 0;
}
