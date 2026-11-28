#ifndef CSTL_DEFAULT_OPS_H
#define CSTL_DEFAULT_OPS_H

#include <stddef.h>

//ops定义
typedef struct cstl_ops{
  int (*cmp)(const void *, const void *);
  size_t (*hash)(const void *);
  const void *(*key_of)(const void *);
  int (*copy)(void *, const void *);
  void (*destroy)(void *);
} cstl_ops;

//获取默认ops的函数
const cstl_ops *cstl_int_ops(void);
const cstl_ops *cstl_str_ops(void);

#endif