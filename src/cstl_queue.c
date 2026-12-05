#include "cstl_list.h"
#include "cstl_default_ops.h"
#include <stdlib.h>
#include <stdlib.h>

typedef struct cstl_queue{
  cstl_list l;
} *cstl_queue;

cstl_queue cstl_queue_create(const size_t size_of_element, const cstl_ops *ops)
{
  cstl_queue q;

  if ((q = malloc(sizeof(struct cstl_queue))) == NULL)
    return NULL;

  if ((q->l = cstl_list_create(size_of_element, ops)) == NULL){
    free(q);
    return NULL;
  }

  return q;
}

void cstl_queue_destroy(cstl_queue q)
{
  cstl_list_destroy(q->l);
  free(q);
}

size_t cstl_queue_get_size(const cstl_queue q)
{
  return cstl_list_get_size(q->l);
}

int cstl_queue_is_empty(const cstl_queue q)
{
  return cstl_list_is_empty(q->l);
}

int cstl_queue_enqueue(cstl_queue q, const void *value)
{
  return cstl_list_insert_to_tail(q->l, value);
}

void *cstl_queue_dequeue(cstl_queue q)
{
  return cstl_list_pop_head(q->l);
}

void *cstl_queue_front(const cstl_queue q)
{
  return cstl_list_get_element(cstl_list_get_head(q->l));
}

void *cstl_queue_rear(const cstl_queue q)
{
  return cstl_list_get_element(cstl_list_get_tail(q->l));
}

void cstl_queue_clear(cstl_queue q)
{
  cstl_list_clear(q->l);
}