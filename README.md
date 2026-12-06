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

## Make files

Makefiles
Typing the same compiler command after every edit gets old! It's time to add make to your toolchain for build automation. Make runs build commands for us and is smart about only running build commands when needed.

Starting with a Makefile in our project's directory:

```make
CC = clang
CFLAGS = -Wall -Wextra

vacuum: main.c battery.c battery.h
	$(CC) $(CFLAGS) -o vacuum main.c battery.c
```

## Sanitizers

A program can compile without warnings and still do some very wrong things. Sanitizers add extra runtime checks to your compiled program to catch bugs as they happen. They do add some overhead though, and only check code that actually executes, so think of them as just another debugging tool.

The -fsanitize compiler flag turns them on:

- -fsanitize=address enables AddressSanitizer (ASan), which detects many out-of-bounds accesses, use-after-free errors, and double frees.
- -fsanitize=undefined enables UndefinedBehaviorSanitizer (UBSan), which detects issues like signed integer overflow, invalid shifts, and some out-of-bounds accesses.

By default, UBSan can report an error and let the program keep running. With -fno-sanitize-recover=all, UBSan stops the program after it reports an error.

### Standard Input

Every C program has three built-in streams declared in <stdio.h>:

- stdin (standard input): where your program reads input (keyboard, redirected file, or pipe)
- stdout (standard output): where printf writes normal output
- stderr (standard error): where you write error messages so they stay separate from stdout

The fgets function from <stdio.h> reads text from stdin into a buffer:

```c
#include <stdio.h>

int main(void) {
  char command[32];
  if (fgets(command, sizeof(command), stdin) == nullptr) {
    fprintf(stderr, "No input read\n");
    return 1;
  }

  printf("Running: %s", command);
  return 0;
}
```

## Exit Codes

Exit codes (sometimes called "return codes" or "status codes") are how programs communicate back whether they ran successfully or not.

- 0 means success!
- Non-zero means failure!

But what failure means depends on the program. For example, grep returns 1 when it fails to find a match, which isn't necessarily an error. Most programs use 1 as a "general" failure code. Other non-zero numbers are used to indicate specific errors, each of which is decided by the program.
