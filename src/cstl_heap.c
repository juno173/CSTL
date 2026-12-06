#include "cstl_heap.h"
#include "cstl_darray.h"
#include "cstl_default_ops.h"
#include <stdlib.h>
#include <string.h>

typedef struct cstl_heap{
  cstl_darray da;
  char *temp;
  size_t size_of_element;
  const cstl_ops *ops;
} *cstl_heap;

static void swap(cstl_heap h, const size_t i1, const size_t i2)
{
  char *a, *b;

  a = (char *)cstl_darray_at(h->da, i1);
  b = (char *)cstl_darray_at(h->da, i2);
  memcpy(h->temp, a, h->size_of_element);
  memcpy(a, b, h->size_of_element);
  memcpy(b, h->temp, h->size_of_element);
}

//传已经push_back的h
static void up(cstl_heap h)
{
  size_t father, target, i;

  if (cstl_heap_get_size(h) <= 1)
    return;

  target = cstl_darray_get_size(h->da) - 1;
  memcpy(h->temp, cstl_darray_at(h->da, target), h->size_of_element);
  for (i = target; i > 0; i = father){
    father = (i - 1) / 2;
    if (h->ops->cmp(h->temp, cstl_darray_at(h->da, father)) < 0)
      memcpy(cstl_darray_at(h->da, i), cstl_darray_at(h->da, father),
      h->size_of_element);
    else
      break;
  }
  memcpy(cstl_darray_at(h->da, i), h->temp, h->size_of_element);
}

//传已经swap和pop完的h
static void down(cstl_heap h, size_t i)
{
  size_t child, j;

  if (cstl_heap_get_size(h) <= 1)
    return;

  memcpy(h->temp, cstl_darray_at(h->da, i), h->size_of_element);
  for (j = i; cstl_darray_get_size(h->da) >= 2 * j + 2; j = child){
    child = 2 * j + 1;
    if (cstl_darray_get_size(h->da) >= 2 * j + 3 
      && h->ops->cmp(cstl_darray_at(h->da, child),
      cstl_darray_at(h->da, child + 1)) > 0)
      child += 1;
    
    if (h->ops->cmp(cstl_darray_at(h->da, child), h->temp) > 0)
      break;
    else
      memcpy(cstl_darray_at(h->da, j), cstl_darray_at(h->da, child),
      h->size_of_element);
  }
  memcpy(cstl_darray_at(h->da, j), h->temp, h->size_of_element);
}

cstl_heap cstl_heap_create(const size_t size_of_element,
  const size_t num_of_elements, const cstl_ops *ops)
{
  cstl_heap h;

  if ((h = malloc(sizeof(struct cstl_heap))) == NULL)
    return NULL;

  if ((h->temp = malloc(size_of_element)) == NULL){
    free(h);
    return NULL;
  }

  if ((h->da = cstl_darray_create(size_of_element, num_of_elements, ops)) == NULL){
    free(h);
    free(h->temp);
    return NULL;
  }

  h->size_of_element = size_of_element;
  h->ops = ops;

  return h;
}

void cstl_heap_destroy(cstl_heap h)
{
  cstl_darray_destroy(h->da);
  free(h->temp);
  free(h);
}

size_t cstl_heap_get_size(const cstl_heap h)
{
  return cstl_darray_get_size(h->da);
}

int cstl_heap_is_empty(const cstl_heap h)
{
  return cstl_darray_is_empty(h->da);
}

int cstl_heap_push(cstl_heap h, const void *value)
{
  int flag;

  if ((flag = cstl_darray_push_back(h->da, value)) != 0)
    return flag;

  up(h);
  return 0;
}

//注意：返回的指针对应的元素的内部内存所有权归你
//返回的指针可能会在任何写入操作后失效
void *cstl_heap_deletemin(cstl_heap h)
{
  if (cstl_heap_is_empty(h))
    return NULL;

  void *p;

  swap(h, 0, cstl_darray_get_size(h->da) - 1);
  p = cstl_darray_pop_back(h->da);
  down(h, 0);
  return p;
}

//不建议改返回的指针的值，除非你知道你在干什么
//返回的指针可能会在任何写入操作后失效
void *cstl_heap_get_min(const cstl_heap h)
{
  return cstl_darray_at(h->da, 0);
}

cstl_heap cstl_heap_build(const size_t size_of_element,
  const size_t num_of_elements, const cstl_ops *ops,
  const void *array)
{
  cstl_heap h;

  if ((h = cstl_heap_create(size_of_element, num_of_elements, ops)) == NULL)
    return NULL;

  const char *p = array;

  for (size_t i = 0; i < num_of_elements; i++)
    if (cstl_darray_push_back(h->da, p + i * size_of_element) != 0){
      cstl_heap_destroy(h);
      return NULL;
    }
  
  if (num_of_elements > 1){
    for (size_t i = (num_of_elements - 2) / 2; i > 0; i--)
      down(h, i);
    down(h, 0);
  }
  return h;
}

void cstl_heap_clear(cstl_heap h)
{
  cstl_darray_clear(h->da);
}