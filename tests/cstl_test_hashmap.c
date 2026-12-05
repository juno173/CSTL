#include "cstl_hashmap.h"
#include "cstl_default_ops.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

int f(const void *key, const void *value, void *extra)
{
  if (strcmp(*(char **)key, "juno07") == 0)
    return *(int *)extra + *(int *)value;
  return 0;
}

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是hashmap相关函数的测试=====\n\n\n");

  cstl_hashmap hm, new_hm;
  char *test[15];
  int test_v[15], *p, num = 173 - 7;

  p = &num;
  for (int i = 0; i < 15; i++)
    if ((test[i] = malloc(7)) == NULL)
      return 1;
  strcpy(test[0], "juno01");
  strcpy(test[1], "juno02");
  strcpy(test[2], "juno03");
  strcpy(test[3], "juno04");
  strcpy(test[4], "juno05");
  strcpy(test[5], "juno06");
  strcpy(test[6], "juno07");
  strcpy(test[7], "juno08");
  strcpy(test[8], "juno09");
  strcpy(test[9], "juno10");
  strcpy(test[10], "juno11");
  strcpy(test[11], "juno12");
  strcpy(test[12], "juno01");
  strcpy(test[13], "juno02");
  strcpy(test[14], "juno03");

  for (int i = 0; i < 15; i++)
    test_v[i] = i + 1;

  assert((hm = cstl_hashmap_create(sizeof(char *), sizeof(int), 10,
    cstl_str_ops(), cstl_int_ops())) != NULL);
  assert(cstl_hashmap_get_size(hm) == 0);
  assert(cstl_hashmap_is_empty(hm) == 1);
  assert(cstl_hashmap_get_capacity(hm) == 11);
  printf("create函数正常\n");
  printf("get_capacity函数正常\n");

  assert(cstl_hashmap_find(hm, &test[0]) == NULL);
  assert(cstl_hashmap_find(hm, &test[12]) == NULL);
  for (int i = 0; i < 10; i++)
    assert(cstl_hashmap_write(&hm, &test[i], &test_v[i]) == 0);
  assert(cstl_hashmap_get_size(hm) == 10);
  assert(cstl_hashmap_get_capacity(hm) == 11);
  for (int i = 0; i < 10; i++)
    assert(*(int *)cstl_hashmap_find(hm, &test[i]) == i + 1);
  assert(cstl_hashmap_write(&hm, &test[12], &test_v[12]) == 0);
  assert(*(int *)cstl_hashmap_find(hm, &test[12]) == 13);
  assert(*(int *)cstl_hashmap_find(hm, &test[0]) == 13);
  assert(cstl_hashmap_write(&hm, &test[13], &test_v[13]) == 0);
  assert(*(int *)cstl_hashmap_find(hm, &test[13]) == 14);
  assert(*(int *)cstl_hashmap_find(hm, &test[1]) == 14);
  assert(cstl_hashmap_write(&hm, &test[14], &test_v[14]) == 0);
  assert(*(int *)cstl_hashmap_find(hm, &test[14]) == 15);
  assert(*(int *)cstl_hashmap_find(hm, &test[2]) == 15);
  assert(cstl_hashmap_get_size(hm) == 10);
  assert(cstl_hashmap_get_capacity(hm) == 11);
  assert(cstl_hashmap_write(&hm, &test[10], &test_v[10]) == 0);
  assert(cstl_hashmap_get_size(hm) == 11);
  assert(cstl_hashmap_get_capacity(hm) == 23);
  assert(cstl_hashmap_write(&hm, &test[11], &test_v[11]) == 0);
  assert(cstl_hashmap_get_size(hm) == 12);
  assert(cstl_hashmap_get_capacity(hm) == 23);
  for (int i = 3; i < 12; i++)
    assert(*(int *)cstl_hashmap_find(hm, &test[i]) == i + 1);
  assert(cstl_hashmap_write(&hm, &test[11], &test_v[11]) == 0);
  assert(cstl_hashmap_get_size(hm) == 12);
  assert(cstl_hashmap_get_capacity(hm) == 23);
  assert(cstl_hashmap_is_empty(hm) == 0);
  printf("write函数正常\n");
  printf("get_size函数正常\n");
  printf("is_empty函数正常\n");
  printf("find函数正常\n");

  cstl_hashmap_erase(hm, &test[12]);
  cstl_hashmap_erase(hm, &test[13]);
  cstl_hashmap_erase(hm, &test[14]);
  assert(cstl_hashmap_find(hm, &test[0]) == NULL);
  assert(cstl_hashmap_find(hm, &test[12]) == NULL);
  assert(cstl_hashmap_find(hm, &test[1]) == NULL);
  assert(cstl_hashmap_find(hm, &test[13]) == NULL);
  assert(cstl_hashmap_find(hm, &test[2]) == NULL);
  assert(cstl_hashmap_find(hm, &test[14]) == NULL);
  assert(cstl_hashmap_get_size(hm) == 9);
  assert(cstl_hashmap_get_capacity(hm) == 23);
  printf("erase函数正常\n");

  assert(cstl_hashmap_foreach(hm, f, p) == 173);
  printf("foreach函数正常\n");

  assert((new_hm = cstl_hashmap_clone(hm)) != NULL);
  cstl_hashmap_destroy(hm);
  for (int i = 3; i < 12; i++)
    assert(*(int *)cstl_hashmap_find(new_hm, &test[i]) == i + 1);
  assert(cstl_hashmap_get_size(new_hm) == 9);
  assert(cstl_hashmap_get_capacity(new_hm) == 23);
  printf("clone函数正常\n");
  printf("destroy函数正常\n");

  cstl_hashmap_clear(new_hm);
  assert(cstl_hashmap_get_size(new_hm) == 0);
  assert(cstl_hashmap_get_capacity(new_hm) == 23);
  printf("clear函数正常\n");

  assert(cstl_hashmap_reserve(&new_hm, 30) == 0);
  assert(cstl_hashmap_get_size(new_hm) == 0);
  assert(cstl_hashmap_get_capacity(new_hm) == 31);
  cstl_hashmap_destroy(new_hm);
  printf("reserve函数正常\n");

  for (int i = 0; i < 15; i++)
    free(test[i]);
  
  printf("\n\n----------hashmap一切正常----------\n\n\n");

  return 0;
}