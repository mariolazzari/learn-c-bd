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

## Command-Line Arguments

Command-line arguments let us pass input when starting a program. To receive those arguments, main takes two parameters:

- argc: The argument count, including the executable name.
- argv: An array of pointers to the argument strings. argv[0] is the executable name.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: length TEXT\n");
        return EXIT_FAILURE;
    }

    printf("%zu\n", strlen(argv[1]));
    return EXIT_SUCCESS;
}
```

## Reading Files

We can use fgets to read a file instead of standard input. fopen opens the file and returns a FILE *: a pointer to a stream object, not to the file's contents.

Let's take a look at a program to print a vacuum's room list from rooms.txt:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    FILE *file = fopen("rooms.txt", "r");
    if (file == nullptr) {
        fprintf(stderr, "Could not open rooms.txt\n");
        return EXIT_FAILURE;
    }

    char line[64];
    while (fgets(line, sizeof(line), file) != nullptr) {
        printf("%s", line);
    }

    int read_failed = ferror(file);
    int close_result = fclose(file);
    if (read_failed || close_result == EOF) {
        fprintf(stderr, "Could not finish reading rooms.txt\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

### End-Of-File vs. Errors

The loop stops when fgets returns a null pointer. That can mean normal end-of-file or a read error.

- ferror returns nonzero if the stream has an error, so we check it before closing the stream.
- fclose releases the stream's resources. It returns zero on success or EOF on failure.

The loop also works with lines longer than the buffer: it prints each piece without adding extra newlines.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    FILE *file = fopen("rooms.txt", "r");
    if (file == nullptr) {
        fprintf(stderr, "Could not open rooms.txt\n");
        return EXIT_FAILURE;
    }

    char line[64];
    while (fgets(line, sizeof(line), file) != nullptr) {
        printf("%s", line);
    }

    int read_failed = ferror(file);
    int close_result = fclose(file);
    if (read_failed || close_result == EOF) {
        fprintf(stderr, "Could not finish reading rooms.txt\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

### Writing Files

If you want to write to a file, open it with fopen in "w" mode and write to it with fprintf. fprintf works just like printf, except you pass the output stream as the first argument instead of always printing to stdout:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    FILE *file = fopen("cleaning.log", "w");
    if (file == nullptr) {
        fprintf(stderr, "Could not open cleaning.log\n");
        return EXIT_FAILURE;
    }

    int write_result = fprintf(file, "Room %d cleaned\n", 3);
    int close_result = fclose(file);
    if (write_result < 0 || close_result == EOF) {
        fprintf(stderr, "Could not save cleaning.log\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

#### Check the Close Too

File output is usually "buffered", meaning the standard library collects bytes in memory and then writes them to the OS in chunks. A successful fprintf call just means the bytes made it into that buffer. The real write can still fail later (with an EOF) when fclose flushes the buffer or closes the stream.

That's why we check both results (fprintf returns a negative number on failure, and fclose returns EOF). Even when fprintf fails, we still want to close the stream.

#### Flushing Standard Output

We never really close stdout, but we can still use fflush to flush any buffered output to it and catch write failures there too. fflush returns EOF on failure, just like fclose. Calling fflush yourself lets you catch write failures before choosing an exit code (and ensures output appears right away instead of getting lost if your program crashes later).

## Errno

"Could not open the file" tells us what failed, but not why. Was the file missing, or did we lack permission to read it?

Many library functions report failure through their return value and store an error code in errno, available through <errno.h>. On our macOS and Linux systems, fopen does this when it fails.

perror, declared in <stdio.h>, prints a message to standard error using the current errno:

```c
FILE *file = fopen("rooms.txt", "r");
if (file == nullptr) {
    perror("rooms.txt");
    return EXIT_FAILURE;
}

if (fclose(file) == EOF) {
    perror("Closing rooms.txt");
    return EXIT_FAILURE;
}
return EXIT_SUCCESS;
```
