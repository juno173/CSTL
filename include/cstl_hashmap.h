#ifndef CSTL_HASHMAP_H
#define CSTL_HASHMAP_H

#include "cstl_default_ops.h"
#include <stddef.h>

typedef struct cstl_node *cstl_node;
typedef struct cstl_hashmap *cstl_hashmap;

cstl_hashmap cstl_hashmap_create(const size_t size_of_key, const size_t size_of_value, 
  const size_t capacity, const cstl_ops *ops_of_key, const cstl_ops *ops_of_value);
void cstl_hashmap_destroy(cstl_hashmap hm);
void cstl_hashmap_clear(cstl_hashmap hm);
size_t cstl_hashmap_get_size(const cstl_hashmap hm);
size_t cstl_hashmap_get_capacity(const cstl_hashmap hm);
int cstl_hashmap_is_empty(const cstl_hashmap hm);
//键存在时，若值相同则不改，值不同则覆盖
//注意：请传入指向hashmap的指针
int cstl_hashmap_write(cstl_hashmap *p_of_hm, const void *key, const void *value);
//注意：当键对应的值被write覆盖或erase时，指针将不再可用
//不建议改返回的指针的值，除非你知道你在干什么
void *cstl_hashmap_find(const cstl_hashmap hm, const void *key);
void cstl_hashmap_erase(cstl_hashmap hm, const void *key);
//对于hashmap中的每个元素，调用f函数
//若f函数返回非0值，则暂停遍历，并返回f函数的返回值，否则遍历全体并返回0
//不要在f中进行对键和值的修改
int cstl_hashmap_foreach(const cstl_hashmap hm, 
  int (*f)(const void *key, const void *value, void *extra), void *extra);
cstl_hashmap cstl_hashmap_clone(const cstl_hashmap hm);
//装填至num个键值对前都不会扩容
//注意：请传入指向hashmap的指针
int cstl_hashmap_reserve(cstl_hashmap *p_of_hm, const size_t num);

#endif