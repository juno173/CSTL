#ifndef CSTL_HEAP_H
#define CSTL_HEAP_H

#include "cstl_default_ops.h"
#include <stddef.h>

typedef struct cstl_heap *cstl_heap;

cstl_heap cstl_heap_create(const size_t size_of_element,
  const size_t num_of_elements, const cstl_ops *ops);
void cstl_heap_destroy(cstl_heap h);
size_t cstl_heap_get_size(const cstl_heap h);
int cstl_heap_is_empty(const cstl_heap h);
int cstl_heap_push(cstl_heap h, const void *value);
//注意：返回的指针对应的元素的内部内存所有权归你
//返回的指针可能会在任何写入操作后失效
void *cstl_heap_deletemin(cstl_heap h);
//不建议改返回的指针的值，除非你知道你在干什么
//返回的指针可能会在任何写入操作后失效
void *cstl_heap_get_min(const cstl_heap h);
cstl_heap cstl_heap_build(const size_t size_of_element,
  const size_t num_of_elements, const cstl_ops *ops,
  const void *array);
void cstl_heap_clear(cstl_heap h);

#endif