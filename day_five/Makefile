CFLAGS = -Wall -Wextra -g -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

VPATH = src

all: main

main: main.o dynamic_array.o

main.o dynamic_array.o: dynamic_array.h

run: main
	@./main

watch:
	@find src -type f | entr -c make run

clean:
	@$(RM) main *.o

.PHONY: all run clean watch
