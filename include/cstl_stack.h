#ifndef CSTL_STACK_H
#define CSTL_STACK_H

#include "cstl_default_ops.h"
#include <stddef.h>

typedef struct cstl_stack *cstl_stack;

cstl_stack cstl_stack_create(const size_t size_of_element, 
  const size_t num_of_element, const cstl_ops *ops);
void cstl_stack_destroy(cstl_stack s);
size_t cstl_stack_get_size(const cstl_stack s);
int cstl_stack_is_empty(const cstl_stack s);
int cstl_stack_push(cstl_stack s, const void *value);
//注意：返回的指针对应的元素的内部内存所有权归你
//指针仅在下次push前有效
void *cstl_stack_pop(cstl_stack s);
//不建议改返回的指针的值，除非你知道你在干什么
//指针仅在下次push前有效
void *cstl_stack_top(const cstl_stack s);
void cstl_stack_clear(cstl_stack s);

#endif