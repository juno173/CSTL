#include "cstl_darray.h"
#include "cstl_default_ops.h"
#include <stdlib.h>
#include <string.h>

typedef struct cstl_darray{
  size_t size;
  size_t capacity;
  void *content;
  size_t size_of_element;
  const cstl_ops *ops;
} *cstl_darray;

//默认扩容两倍
static int cstl_darray_largen(cstl_darray da)
{
  cstl_darray temp;

  temp = realloc(da->content, 2 * da->capacity * da->size_of_element);

  if (!temp)
    return -1;
  da->content = temp;
  da->capacity *= 2;
  return 0;
}

//用于位置上没有旧数据时
static int cstl_darray_add(cstl_darray da, const size_t i, const void *value)
{
  if (i >= da->capacity)
    return -2;

  if (da->ops->copy)
    return da->ops->copy((char *)da->content + da->size_of_element * i, value);

  else
    memcpy((char *)da->content + da->size_of_element * i, value, da->size_of_element);
  return 0;
}

cstl_darray cstl_darray_create(const size_t size_of_element,
  const size_t num_of_elements,
  const cstl_ops *ops)
{
  if (num_of_elements == 0 || size_of_element == 0 || ops == NULL)
    return NULL;

  cstl_darray da;

  if ((da = malloc(sizeof(struct cstl_darray))) == NULL)
    return NULL;

  da->capacity = num_of_elements;
  da->size = 0;
  da->size_of_element = size_of_element;
  da->ops = ops;
  if ((da->content = malloc(size_of_element * num_of_elements)) == NULL){
    free(da);
    return NULL;
  }

  return da;
}

void cstl_darray_destroy(cstl_darray da)
{
  if (da->ops->destroy)
    for (size_t i = 0; i < da->size; i++)
      da->ops->destroy((char *)da->content + i * da->size_of_element);
  
  free(da->content);
  free(da);
}

size_t cstl_darray_get_size(const cstl_darray da)
{
  return da->size;
}

size_t cstl_darray_get_capacity(const cstl_darray da)
{
  return da->capacity;
}

int cstl_darray_is_empty(const cstl_darray da)
{
  return da->size == 0;
}

int cstl_darray_reserve(cstl_darray da, const size_t num)
{
  if (num < da->size || num == 0)
    return -3;

  cstl_darray temp;

  temp = realloc(da->content, num * da->size_of_element);

  if (!temp)
    return -1;
  da->content = temp;
  da->capacity = num;
  return 0;
}

int cstl_darray_shrink(cstl_darray da)
{
  if (cstl_darray_is_empty(da))
    return -3;

  void *temp;

  temp = realloc(da->content, da->size * da->size_of_element);

  if (!temp)
    return -1;
  da->content = temp;
  da->capacity = da->size;
  return 0;
}

void *cstl_darray_at(const cstl_darray da, const size_t i)
{
  if (i >= da->size)
    return NULL;
  return (char *)da->content + da->size_of_element * i;
}

int cstl_darray_write(cstl_darray da, const size_t i, const void *value)
{
  if (i >= da->size)
    return -2;

  if (da->ops->destroy)
    da->ops->destroy((char *)da->content + da->size_of_element * i);

  if (da->ops->copy)
    return da->ops->copy((char *)da->content + da->size_of_element * i, value);

  else
    memcpy((char *)da->content + da->size_of_element * i, value, da->size_of_element);
  return 0;
}

void *cstl_darray_get_array(const cstl_darray da)
{
  return da->content;
}

int cstl_darray_push_back(cstl_darray da, const void *value)
{
  int flag;

  if (da->size >= da->capacity)
    if (cstl_darray_largen(da) == -1)
      return -1;

  if ((flag = cstl_darray_add(da, da->size, value)) == 0){
    da->size++;
    return 0;
  }
  return flag;
}

void *cstl_darray_pop_back(cstl_darray da)
{
  if (cstl_darray_is_empty(da))
    return NULL;
  return (char *)da->content + da->size_of_element * --da->size;
}

int cstl_darray_insert(cstl_darray da, const size_t i, const void *value)
{
  int flag;

  if (i > da->size)
    return -2;

  if (da->size >= da->capacity)
    if (cstl_darray_largen(da) == -1)
      return -1;

  memmove((char *)da->content + da->size_of_element * (i + 1), 
    (char *)da->content + da->size_of_element * i, 
    (da->size - i) * da->size_of_element);
  
  if ((flag = cstl_darray_add(da, i, value)) == 0){
    da->size++;
    return 0;
  }
  memmove((char *)da->content + da->size_of_element * i, 
    (char *)da->content + da->size_of_element * (i + 1), 
    (da->size - i) * da->size_of_element);
  return flag;
}

int cstl_darray_erase(cstl_darray da, const size_t i)
{
  if (i >= da->size)
    return -2;

  if (da->ops->destroy)
    da->ops->destroy((char *)da->content + da->size_of_element * i);

  memmove((char *)da->content + da->size_of_element * i, 
    (char *)da->content + da->size_of_element * (i + 1), 
    (da->size - i - 1) * da->size_of_element);
    
  da->size--;
  return 0;
}

void cstl_darray_clear(cstl_darray da)
{
  if (da->ops->destroy){
    for (size_t i = 0; i < da->size; i++)
      da->ops->destroy((char *)da->content + da->size_of_element * i);
  }

  da->size = 0;
}

int cstl_darray_fill(cstl_darray da, const void *value)
{
  int flag;

  for (size_t i = 0; i < da->size; i++)
    if ((flag = cstl_darray_write(da, i, value)) != 0)
      return flag;

  for (size_t i = da->size; i < da->capacity; i++, da->size++)
    if ((flag = cstl_darray_add(da, i, value)) != 0)
      return flag;

  return 0;
}

int cstl_darray_clone(const cstl_darray da, cstl_darray *new_da)
{
  int flag;

  if ((*new_da = cstl_darray_create(da->size_of_element, da->capacity, da->ops)) == NULL)
    return -1;

  if (da->ops->copy){
    for (size_t i = 0; i < da->size; i++, (*new_da)->size++)
      if ((flag =
          da->ops->copy(
          (char *)(*new_da)->content + (*new_da)->size_of_element * i, 
          (char *)da->content + da->size_of_element * i)) 
          != 0){
        cstl_darray_destroy(*new_da);
        *new_da = NULL;
        return flag;
          }
  }
  else
    for (size_t i = 0; i < da->size; i++)
      memcpy((char *)(*new_da)->content + (*new_da)->size_of_element * i,
        (char *)da->content + da->size_of_element * i,
        da->size_of_element);

  (*new_da)->size = da->size;
    
  return 0;
}

void *cstl_darray_find(const cstl_darray da, const void *target, 
  int (*cmp)(const void *, const void *))
{
  for (size_t i = 0; i < da->size; i++)
    if (!cmp(target, (char *)da->content + da->size_of_element * i))
      return (char *)da->content + da->size_of_element * i;
  return NULL;
}

void cstl_darray_print(const cstl_darray da, void (*print)(const void *))
{
  for (size_t i = 0; i < da->size; i++)
    print((char *)da->content + da->size_of_element * i);
}