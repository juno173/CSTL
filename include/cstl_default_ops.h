#ifndef CSTL_DEFAULT_OPS_H
#define CSTL_DEFAULT_OPS_H

#include <stddef.h>

//ops定义
//自定义ops时，若无对应函数，填NULL
typedef struct cstl_ops{
  int (*cmp)(const void *p_of_a, const void *p_of_b);
  size_t (*hash)(const void *p_of_value);
  const void *(*key_of)(const void *p_of_value);
  int (*copy)(void *address, const void *p_of_value);
  void (*destroy)(void *address);
} cstl_ops;

//获取int_ops的函数
const cstl_ops *cstl_int_ops(void);
//获取str_ops的函数
const cstl_ops *cstl_str_ops(void);

#endif