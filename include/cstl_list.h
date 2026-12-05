#ifndef CSTL_LIST_H
#define CSTL_LIST_H

#include "cstl_default_ops.h"
#include <stddef.h>

typedef struct cstl_list_node cstl_list_node;
typedef struct cstl_list_header cstl_list_header;
typedef cstl_list_header *cstl_list;
typedef cstl_list_node *cstl_list_position;

cstl_list cstl_list_create(const size_t size_of_element, const cstl_ops *ops);
void cstl_list_destroy(cstl_list l);
size_t cstl_list_get_size(const cstl_list l);
int cstl_list_is_empty(const cstl_list l);
int cstl_list_insert_to_head(cstl_list l, const void *value);
int cstl_list_insert_to_tail(cstl_list l, const void *value);
int cstl_list_destroy_head(cstl_list l);
int cstl_list_destroy_tail(cstl_list l);
//注意：返回的指针对应的内存所有权归你
//哪怕无内部资源，也请在不用后free返回的指针
void *cstl_list_pop_head(cstl_list l);
//注意：返回的指针对应的内存所有权归你
//哪怕无内部资源，也请在不用后free返回的指针
void *cstl_list_pop_tail(cstl_list l);
cstl_list_position cstl_list_get_head(const cstl_list l);
cstl_list_position cstl_list_get_tail(const cstl_list l);
cstl_list_position cstl_list_get_next(const cstl_list_position p);
cstl_list_position cstl_list_get_last(const cstl_list_position p);
//不建议改返回的指针的值，除非你知道你在干什么
void *cstl_list_get_element(const cstl_list_position p);
//请确保p指向l中的节点，同时p未被删除
int cstl_list_insert_before(cstl_list l, cstl_list_position p, const void *value);
//请确保p指向l中的节点，同时p未被删除
int cstl_list_insert_after(cstl_list l, cstl_list_position p, const void *value);
//此操作会使p不再可用
int cstl_list_destroy_node(cstl_list l, cstl_list_position p);
//cmp应在两个形参“相等”时返回0
cstl_list_position cstl_list_find(const cstl_list l, const void *target,
  int (*cmp)(const void *target, const void *content));
void cstl_list_clear(cstl_list l);
cstl_list cstl_list_clone(const cstl_list l);
//judge应在形参是想要删除的内容时返回0
void cstl_list_destroy_if(cstl_list l, int (*judge)(const void *content));

#endif