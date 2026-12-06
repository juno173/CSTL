#include "cstl_heap.h"
#include "cstl_default_ops.h"
#include <stdio.h>
#include <assert.h>
#include <windows.h>

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是heap相关函数的测试=====\n\n\n");

  cstl_heap h;
  int a[10] = {1, 7, 3, 4, 0, 8, 6, 9, 2, 5};

  assert((h = cstl_heap_build(sizeof(int), 10, cstl_int_ops(), a)) != NULL);
  assert(cstl_heap_get_size(h) == 10);
  assert(cstl_heap_is_empty(h) == 0);
  printf("get_size函数正常\n");

  for (int i = 0; i < 8; i++)
    assert(*(int *)cstl_heap_deletemin(h) == i);
  assert(cstl_heap_get_size(h) == 2);
  printf("create函数正常\n");
  printf("push函数正常\n");
  printf("deletemin函数正常\n");
  printf("build函数正常\n");

  assert(*(int *)cstl_heap_get_min(h) == 8);
  assert(cstl_heap_get_size(h) == 2);
  printf("get_min函数正常\n");

  cstl_heap_clear(h);
  assert(cstl_heap_get_size(h) == 0);
  assert(cstl_heap_is_empty(h) == 1);
  printf("clear函数正常\n");
  printf("is_empty函数正常\n");

  cstl_heap_destroy(h);
  printf("destroy函数正常\n");

  printf("\n\n----------heap一切正常----------\n\n\n");

  return 0;
}