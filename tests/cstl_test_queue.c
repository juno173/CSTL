#include "cstl_queue.h"
#include "cstl_default_ops.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <windows.h>

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是queue相关函数的测试=====\n\n\n");

  cstl_queue q;
  int *p;

  assert((q = cstl_queue_create(sizeof(int), cstl_int_ops())) != NULL);
  printf("create函数正常\n");

  for (int i = 0; i < 200; i++)
    assert(cstl_queue_enqueue(q, &i) == 0);
  assert(cstl_queue_get_size(q) == 200);
  for (int i = 0; i < 100; i++){
    p = (int *)cstl_queue_dequeue(q);
    assert(*p == i);
    free(p);
  }
    assert(cstl_queue_is_empty(q) == 0);
  assert(cstl_queue_get_size(q) == 100);
  printf("dequeue函数正常\n");
  printf("get_size函数正常\n");
  printf("enqueue函数正常\n");

  assert(*(int *)cstl_queue_front(q) == 100);
  assert(*(int *)cstl_queue_rear(q) == 199);
  assert(cstl_queue_get_size(q) == 100);
  printf("front函数正常\n");
  printf("rear函数正常\n");

  cstl_queue_clear(q);
  assert(cstl_queue_get_size(q) == 0);
  assert(cstl_queue_is_empty(q) == 1);
  assert(cstl_queue_dequeue(q) == NULL);
  printf("clear函数正常\n");
  printf("is_empty函数正常\n");

  cstl_queue_destroy(q);
  printf("destroy函数正常\n");

  printf("\n\n----------queue一切正常----------\n\n\n");

  return 0;
}