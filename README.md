# Learn C

## Compiling

```c
#include <stdio.h>

int main(void) {
    printf("iSuck is ready to clean!\n");
    return 0;
}
```

```sh
clang -std=c23 -o vacuum main.c
```

## Compiler Flags

Compiler flags control how our code is built, and there are a lot of them. Try running clang --help for "fun". Starting with a simple example:

```sh
clang -Wall -Wextra -o vacuum main.c
```

- -Wall enables warnings about common mistakes, like defining a local variable and never using it. Maybe it's harmless, or maybe you forgot to use it in a calculation.
- -Wextra enables additional warnings.

Just because something compiles successfully doesn't mean it's correct! The -Werror flag treats warnings as errors, so a warning makes the build fail.

### Optimization

Optimization flags ask the compiler to transform the code while preserving its defined behavior:

- -O0 disables most optimizations and is Clang's default.
- -O2 enables optimizations commonly used for release builds.

Optimization can make compilation slower and the resulting program faster.

```c
#include <stdio.h>

int main(void) {
  const char *steps[] = {"Fuel the rocket", "Board the crew",
                         "Start the countdown"};
  int count = 3;
  for (int i = 0; i < 3; i++) {
    printf("%d. %s\n", i + 1, steps[i]);
  }
  return 0;
}
```

```sh
clang -std=c23 -Wall -Wextra -o vacuum main.c
```

### Multiple files

```sh
clang -std=c23 -Wall -Wextra -o launch main.c checklist.c
```
