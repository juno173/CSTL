CC       := gcc
CPPFLAGS := -Iinclude
CFLAGS   := -std=c11 -Wall -Wextra -Werror -O2 -g -MMD -MP

SRC      := $(wildcard src/*.c)
OBJ      := $(SRC:.c=.o)
TESTS    := $(basename $(wildcard tests/*.c))
EXAMPLES := $(basename $(wildcard examples/*.c))

all: lib                                  

lib: $(OBJ)                               

src/%.o: src/%.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

tests/%.exe: tests/%.c $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(OBJ) -o $@

examples/%.exe: examples/%.c $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(OBJ) -o $@

test: $(OBJ) $(addsuffix .exe,$(TESTS))     
	@for t in $(TESTS); do \
		echo "== $$t"; ./$$t.exe || exit 1; \
	done

run: $(OBJ) $(addsuffix .exe,$(EXAMPLES))  
	@for e in $(EXAMPLES); do \
		echo "== $$e"; ./$$e.exe; \
	done

clean:
	rm -f src/*.o src/*.d
	rm -f tests/*.exe tests/*.d
	rm -f examples/*.exe examples/*.d

-include $(OBJ:.o=.d) $(TESTS:=.d) $(EXAMPLES:=.d)

.PHONY: all lib test run clean