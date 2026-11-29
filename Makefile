CC       := gcc
CPPFLAGS := -Iinclude
CFLAGS   := -std=c11 -Wall -Wextra -Werror -O2 -g -MMD -MP

# 若编译选项中含 NDEBUG，则关闭测试
ifneq ($(findstring NDEBUG,$(CPPFLAGS) $(CFLAGS)),)
  TESTS_DISABLED := 1
endif

SRC := $(wildcard src/*.c)
OBJ := $(patsubst src/%.c,build/src/%.o,$(SRC))

ifndef TESTS_DISABLED
  TESTS := $(wildcard tests/*.c)
  TEXE  := $(patsubst tests/%.c,build/tests/%.exe,$(TESTS))
  TWIN  := $(subst /,\,$(TEXE))
endif

all: lib
lib: $(OBJ)

build/src/%.o: src/%.c
	@if not exist build\src mkdir build\src
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/tests/%.exe: tests/%.c $(OBJ)
	@if not exist build\tests mkdir build\tests
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(OBJ) -o $@

ifdef TESTS_DISABLED
test:
	@echo NDEBUG is defined: tests are disabled, nothing to do.
else
test: $(OBJ) $(TEXE)
	@$(if $(TESTS),,$(error no test files found in tests/))
	@$(foreach t,$(TWIN),echo == $(t) && $(t) && ) echo ALL TESTS PASSED
endif

clean:
	@-rmdir /S /Q build 2>nul
	@echo clean done

-include $(OBJ:.o=.d) $(TEXE:.exe=.d)

.PHONY: all lib test clean