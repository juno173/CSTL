#include "cstl_list.h"
#include "cstl_default_ops.h"
#include <assert.h>
#include <stdio.h>
#include <windows.h>

int cmp(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;

  return (x > y) - (x < y);
}

int judge(const void *content)
{
  return *(int *)content != 173;
}

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是list相关函数的测试=====\n\n\n");

  cstl_list l, new_l;
  cstl_list_position p, other_p;
  int *a, b = 173;
  a = &b;

  assert((l = cstl_list_create(sizeof(int), cstl_int_ops())) != NULL);
  assert(cstl_list_get_size(l) == 0);
  assert(cstl_list_is_empty(l) == 1);
  printf("create函数正常\n");

  for (int i = 0; i < 10000; i++)
    cstl_list_insert_to_tail(l, &i);
  assert(cstl_list_is_empty(l) == 0);
  assert(cstl_list_get_size(l) == 10000);
  assert((p = cstl_list_find(l, a, cmp)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == 173);
  assert((p = cstl_list_get_head(l)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == 0);
  assert((p = cstl_list_get_tail(l)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == 9999);
  printf("is_empty函数正常\n");
  printf("get_size函数正常\n");
  printf("find函数正常\n");
  printf("get_element函数正常\n");
  printf("get_head函数正常\n");
  printf("insert_to_tail函数正常\n");
  printf("get_tail函数正常\n");

  for (int i = 0; i < 1000; i++){
    assert(cstl_list_destroy_head(l) == 0);
    assert(cstl_list_destroy_tail(l) == 0);
  }
  assert(cstl_list_get_size(l) == 8000);
  assert((p = cstl_list_get_head(l)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == 1000);
  assert((p = cstl_list_get_tail(l)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == 8999);
  printf("destroy_head函数正常\n");
  printf("destroy_tail函数正常\n");

  for (int i = 0; i < 1000; i++)
    cstl_list_insert_to_head(l, a);
  assert(cstl_list_get_size(l) == 9000);
  assert((p = cstl_list_get_head(l)) != NULL);
  for (int i = 0; i < 999; i++){
    assert(other_p = cstl_list_get_next(p));
    p = other_p;
  }
  assert(*(int *)cstl_list_get_element(p) == 173);
  assert(other_p = cstl_list_get_next(p));
  assert(*(int *)cstl_list_get_element(other_p) == 1000);
  assert(other_p = cstl_list_get_last(other_p));
  assert(other_p == p);
  printf("insert_to_head函数正常\n");
  printf("get_next函数正常\n");
  printf("get_last函数正常\n");

  assert(cstl_list_insert_to_tail(l, a) == 0);
  assert((p = cstl_list_get_tail(l)) != NULL);
  assert(cstl_list_insert_after(l, p, a) == 0);
  assert(cstl_list_insert_before(l, p, a) == 0);
  assert(cstl_list_get_next(p) == cstl_list_get_tail(l));
  assert(other_p = cstl_list_get_last(p));
  assert(*(int *)cstl_list_get_element(p) == 173);
  printf("insert_before函数正常\n");
  printf("insert_after函数正常\n");

  assert(cstl_list_destroy_node(l, cstl_list_get_next(p)) == 0);
  assert(cstl_list_destroy_node(l, cstl_list_get_last(p)) == 0);
  assert(cstl_list_destroy_node(l, p) == 0);
  assert((p = cstl_list_get_tail(l)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == 8999);
  assert(cstl_list_get_size(l) == 9000);
  printf("destroy_node函数正常\n");

  cstl_list_destroy_if(l, judge);
  assert(cstl_list_get_size(l) == 8000);
  printf("destroy_if函数正常\n");

  assert((new_l = cstl_list_clone(l)) != NULL);
  assert(cstl_list_get_size(l) == cstl_list_get_size(new_l));
  assert((p = cstl_list_get_tail(l)) != NULL);
  assert((other_p = cstl_list_get_tail(new_l)) != NULL);
  assert(*(int *)cstl_list_get_element(p) == *(int *)cstl_list_get_element(other_p));
  printf("clone函数正常\n");

  cstl_list_clear(l);
  assert(cstl_list_get_size(l) == 0);
  printf("clear函数正常\n");

  cstl_list_destroy(l);
  cstl_list_destroy(new_l);
  printf("destroy函数正常\n");

  printf("\n\n----------list一切正常----------\n\n\n");

  return 0;
}