CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

VPATH = src

all: main

main: main.o node.o

main.o node.o: node.h

run: main
	@./main

watch:
	@find src -type f | entr -c make run

clean:
	@$(RM) main *.o

.PHONY: all run clean watch
