CC       := gcc
CPPFLAGS := -Iinclude
CFLAGS   := -std=c11 -Wall -Wextra -Werror -O2 -g -MMD -MP

ifneq ($(findstring NDEBUG,$(CPPFLAGS) $(CFLAGS)),)
  TESTS_DISABLED := 1
endif

SRC  := $(wildcard src/*.c)
OBJ  := $(patsubst src/%.c,build/src/%.o,$(SRC))

ifndef TESTS_DISABLED
  TESTS := $(wildcard tests/*.c)
  TEXE  := $(patsubst tests/%.c,build/tests/%.exe,$(TESTS))
  TWIN  := $(subst /,\,$(TEXE))
endif

# ---- project：多文件程序，全部链接成一个可执行文件 ----
PROJ_SRC := $(wildcard project/*.c)
PROJ_OBJ := $(patsubst project/%.c,build/project/%.o,$(PROJ_SRC))
PROG     := build/project/program.exe
PWIN     := $(subst /,\,$(PROG))

all: lib
lib: $(OBJ)

build/src/%.o: src/%.c
	@if not exist build\src mkdir build\src
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/tests/%.o: tests/%.c
	@if not exist build\tests mkdir build\tests
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/tests/%.exe: build/tests/%.o $(OBJ)
	$(CC) $< $(OBJ) -o $@

build/project/%.o: project/%.c
	@if not exist build\project mkdir build\project
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(PROG): $(PROJ_OBJ) $(OBJ)
	$(CC) $(PROJ_OBJ) $(OBJ) -o $@

ifdef TESTS_DISABLED
test:
	@echo NDEBUG is defined: tests are disabled, nothing to do.
else
test: $(OBJ) $(TEXE)
	@$(if $(TESTS),,$(error no test files found in tests/))
	@chcp 65001 >nul & $(foreach t,$(TWIN),echo == $(t) && $(t) && ) echo 全部测试通过
endif

run: $(PROG)
	@$(if $(wildcard project/main.c),,$(error project/main.c not found))
	@chcp 65001 >nul & $(PWIN) && echo 程序运行结束

clean:
	@-rmdir /S /Q build 2>nul
	@echo clean done

-include $(OBJ:.o=.d) $(TEXE:.exe=.d) $(PROJ_OBJ:.o=.d)

.PRECIOUS: build/tests/%.o build/project/%.o

.PHONY: all lib test run clean