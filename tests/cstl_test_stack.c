#include "cstl_stack.h"
#include "cstl_default_ops.h"
#include <stdio.h>
#include <assert.h>
#include <windows.h>

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是stack相关函数的测试=====\n\n\n");

  cstl_stack s;

  assert((s = cstl_stack_create(sizeof(int), 100, cstl_int_ops())) != NULL);
  printf("create函数正常\n");

  for (int i = 0; i < 200; i++)
    assert(cstl_stack_push(s, &i) == 0);
  assert(cstl_stack_get_size(s) == 200);
  for (int i = 1; i < 200; i++)
    assert(*(int *)cstl_stack_pop(s) == 200 - i);
  assert(cstl_stack_get_size(s) == 1);
  assert(cstl_stack_is_empty(s) == 0);
  printf("create函数正常\n");
  printf("push函数正常\n");
  printf("get_size函数正常\n");
  printf("pop函数正常\n");

  assert(*(int *)cstl_stack_top(s) == 0);
  assert(cstl_stack_get_size(s) == 1);
  cstl_stack_clear(s);
  assert(cstl_stack_is_empty(s) == 1);
  printf("top函数正常\n");
  printf("is_empty函数正常\n");
  printf("clear函数正常\n");

  cstl_stack_destroy(s);
  printf("destroy函数正常\n");

  printf("\n\n----------stack一切正常----------\n\n\n");

  return 0;
}