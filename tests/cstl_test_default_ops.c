#include "cstl_default_ops.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main()
{
  SetConsoleOutputCP(CP_UTF8);

  printf("\n\n=====以下是default_ops相关函数的测试=====\n\n\n");

  const cstl_ops *int_ops = cstl_int_ops(), *str_ops = cstl_str_ops();
  const char *str1 = "juno", *str2 = "juno173";
  char **address;

  assert((address = malloc(sizeof(char *))) != NULL);

  assert(int_ops->copy == NULL);
  assert(int_ops->destroy == NULL);
  assert(int_ops->key_of == NULL);
  for (int i = 0, j = 1; i < 1000; i++, j++){
    assert(int_ops->cmp(&i, &j) < 0);
    assert(int_ops->cmp(&j, &i) > 0);
    assert(int_ops->cmp(&i, &i) == 0);
    assert(int_ops->hash(&j) == (size_t)j);
  }
  printf("默认int_ops函数正常\n");

  assert(str_ops->key_of == NULL);
  assert(str_ops->cmp(&str1, &str2) < 0);
  assert(str_ops->cmp(&str2, &str1) > 0);
  assert(str_ops->cmp(&str1, &str1) == 0);
  assert(str_ops->copy(address, &str1) == 0);
  assert(str_ops->cmp(&str1, address) == 0 && str1 != *address);
  assert(str_ops->hash(&str1) != str_ops->hash(&str2));
  assert(str_ops->hash(&str1) == str_ops->hash(address));
  str_ops->destroy(address);
  printf("默认str_ops函数正常\n");

  free(address);

  printf("\n\n----------default_ops一切正常----------\n\n\n");

  return 0;
}