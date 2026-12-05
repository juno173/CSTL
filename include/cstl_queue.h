#ifndef CSTL_QUEUE_H
#define CSTL_QUEUE_H

#include "cstl_default_ops.h"
#include <stddef.h>

typedef struct cstl_queue *cstl_queue;

cstl_queue cstl_queue_create(const size_t size_of_element, const cstl_ops *ops);
void cstl_queue_destroy(cstl_queue q);
size_t cstl_queue_get_size(const cstl_queue q);
int cstl_queue_is_empty(const cstl_queue q);
int cstl_queue_enqueue(cstl_queue q, const void *value);
//注意：返回的指针对应的内存所有权归你
//哪怕无内部资源，也请在不用后free返回的指针
void *cstl_queue_dequeue(cstl_queue q);
//不建议改返回的指针的值，除非你知道你在干什么
void *cstl_queue_front(const cstl_queue q);
//不建议改返回的指针的值，除非你知道你在干什么
void *cstl_queue_rear(const cstl_queue q);
void cstl_queue_clear(cstl_queue q);

#endif