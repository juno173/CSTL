#ifndef CSTL_DARRAY_H
#define CSTL_DARRAY_H

#include "cstl_default_ops.h"
#include <stddef.h>

typedef struct cstl_darray *cstl_darray;

cstl_darray cstl_darray_create(const size_t size_of_element,
  const size_t num_of_elements,
  const cstl_ops *ops);
void cstl_darray_destroy(cstl_darray da);
size_t cstl_darray_get_size(const cstl_darray da);
size_t cstl_darray_get_capacity(const cstl_darray da);
int cstl_darray_is_empty(const cstl_darray da);
int cstl_darray_reserve(cstl_darray da, const size_t num);
int cstl_darray_shrink(cstl_darray da);
//不建议改返回的指针的值，除非你知道你在干什么
//返回的指针可能会在任何写入操作后失效
void *cstl_darray_at(const cstl_darray da, const size_t i);
//注意：会覆盖位置上的原有数据
int cstl_darray_write(cstl_darray da, const size_t i, const void *value);
//不建议改返回的数组，除非你知道你在干什么
//返回的指针可能会在任何写入操作后失效
void *cstl_darray_get_array(const cstl_darray da);
int cstl_darray_push_back(cstl_darray da, const void *value);
//注意：返回的指针对应的元素的内部内存所有权归你
//返回的指针可能会在任何写入操作后失效
void *cstl_darray_pop_back(cstl_darray da);
int cstl_darray_insert(cstl_darray da, const size_t i, const void *value);
int cstl_darray_erase(cstl_darray da, const size_t i);
void cstl_darray_clear(cstl_darray da);
int cstl_darray_fill(cstl_darray da, const void *value);
int cstl_darray_clone(const cstl_darray da, cstl_darray *new_da);
//返回的指针可能会在任何写入操作后失效
void *cstl_darray_find(const cstl_darray da, const void *target, 
  int (*cmp)(const void *, const void *));
void cstl_darray_print(const cstl_darray da, void (*print)(const void *));

#endif