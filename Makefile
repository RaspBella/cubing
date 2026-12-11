.PHONY: all clean

DIRS=docs/pbs docs/comps docs/db/pbs docs/db/comps

CFLAGS=-Iinc -Wall -Wextra -Werror -Og -ggdb

SRC=$(wildcard src/*.c src/pb/*.c)
OBJ=$(notdir $(SRC:%.c=%.o))

BIN=gen

all: $(BIN)
	mkdir -p $(DIRS)
	./$<

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: src/pb/%.c
	printf '#define PB(...) __VA_ARGS__\nconst struct pb pb_$* = {\n#include "$<"\n};' |\
		$(CC) $(CFLAGS) -include src/pbs.h -c -x c - -o $@

comps.o: src/comps.c
	printf '#include <stddef.h>\n#define COMP(ID, ...) { ID, __VA_ARGS__ },\nconst char *comps[][2] = {\n#include "$<"\n};\nconst size_t comp_count = sizeof(comps)/sizeof(comps[0]);' |\
		$(CC) $(CFLAGS) -c -x c - -o $@

clean:
	rm -rf $(BIN) $(OBJ) $(DIRS)
