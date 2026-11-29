#include "cstl_darray.h"
#include "cstl_default_ops.h"
#include <assert.h>
#include <stdio.h>
#include <windows.h>

static int darray_test_cmp(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;

  return (x > y) - (x < y);
}

static void darray_test_print(const void *k)
{
  printf("%d ", *(int *)k);
}

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是darray相关函数的测试=====\n\n\n");

  cstl_darray da;
  int a = 173, b = 2000, c = 114514;
  int *p = &a, *q = &b, *r = &c;

  assert((da = cstl_darray_create(sizeof(int), 10000, cstl_int_ops())) != NULL);
  printf("create函数正常\n");

  assert(cstl_darray_get_capacity(da) == 10000);
  printf("get_capacity函数正常\n");

  assert(cstl_darray_is_empty(da) == 1);
  assert(cstl_darray_fill(da, p) == 0);
  for (int i = 0; i < 10000; i++)
    assert(*(int *)cstl_darray_at(da, i) == 173);
  assert(cstl_darray_at(da, 114514) == NULL);
  assert(cstl_darray_get_size(da) == 10000);
  printf("get_size函数正常\n");
  printf("fill函数正常\n");
  printf("at函数正常\n");

  cstl_darray_clear(da);
  assert(cstl_darray_get_size(da) == 0);
  printf("clear函数正常\n");

  for (int i = 0; i < 5000; i++)
    assert(cstl_darray_push_back(da, &i) == 0);
  for (int i = 0; i < 5000; i++)
    assert(*(int *)cstl_darray_at(da, i) == i);
  printf("push_back函数正常\n");

  assert(cstl_darray_is_empty(da) == 0);
  printf("is_empty函数正常\n");

  assert(cstl_darray_shrink(da) == 0);
  assert(cstl_darray_get_capacity(da) == 5000);
  for (int i = 0; i < 5000; i++)
    assert(*(int *)cstl_darray_at(da, i) == i);
  printf("shrink函数正常\n");

  assert(cstl_darray_reserve(da, 7000) == 0);
  assert(cstl_darray_get_capacity(da) == 7000);
  for (int i = 0; i < 5000; i++)
    assert(*(int *)cstl_darray_at(da, i) == i);
  printf("reserve函数正常\n");

  assert(cstl_darray_write(da, 2000, p) == 0);
  assert(*(int *)cstl_darray_at(da, 2000) == 173);
  assert(cstl_darray_write(da, 114514, p) == -2);
  printf("write函数正常\n");

  cstl_darray_write(da, 2000, q);

  int *array = (int *)cstl_darray_get_array(da);
  for (int i = 0; i < 5000; i++)
    assert(array[i] == *(int *)cstl_darray_at(da, i));
  printf("get_array函数正常\n");

  for (int i = 0; i < 1000; i++)
    assert(*(int *)cstl_darray_pop_back(da) == 4999 - i);
  assert(cstl_darray_get_size(da) == 4000);
  printf("pop_back函数正常\n");

  for (int i = 1000; i < 2000; i++)
    assert(cstl_darray_insert(da, i, r) == 0);
  for (int i = 0; i < 1000; i++)
    assert(*(int *)cstl_darray_at(da, i) == i);
  for (int i = 1000; i < 2000; i++)
    assert(*(int *)cstl_darray_at(da, i) == 114514);
  for (int i = 2000; i < 3000; i++)
    assert(*(int *)cstl_darray_at(da, i) == i - 1000);
  assert(cstl_darray_get_size(da) == 5000);
  assert(cstl_darray_insert(da, 1919810, r) == -2);
  printf("insert函数正常\n");

  for (int i = 0; i < 1000; i++)
    assert(cstl_darray_erase(da, 1000) == 0);
  assert(cstl_darray_get_size(da) == 4000);
  for (int i = 0; i < 4000; i++)
    assert(*(int *)cstl_darray_at(da, i) == i);
  assert(cstl_darray_erase(da, 1919810) == -2);
  printf("erase函数正常\n");

  cstl_darray new_da;
  assert(cstl_darray_clone(da, &new_da) == 0);
  assert(cstl_darray_get_size(new_da) == 4000);
  assert(cstl_darray_get_capacity(new_da) == 7000);
  for (int i = 0; i < 4000; i++)
    assert(*(int *)cstl_darray_at(da, i) == *(int *)cstl_darray_at(new_da, i));
  printf("clone函数正常\n");

  assert(cstl_darray_find(da, p, darray_test_cmp) == cstl_darray_at(da, 173));
  printf("find函数正常\n");

  for (int i = 0; i < 3900; i++)
    cstl_darray_erase(da, 100);
  cstl_darray_print(da, darray_test_print);
  printf("\n以上应是0到99的顺序整数，若是则print函数正常\n");

  cstl_darray_destroy(da);
  cstl_darray_destroy(new_da);
  printf("destroy函数正常\n");

  printf("\n\n----------darray一切正常----------\n\n\n");

  return 0;
}