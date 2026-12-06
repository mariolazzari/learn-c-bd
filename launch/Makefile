CC = clang
CFLAGS = -std=c23 -Wall -Wextra -g -fsanitize=undefined -fno-sanitize-recover=all

launch: main.c checklist.c checklist.h
	$(CC) $(CFLAGS) main.c checklist.c -o launch
