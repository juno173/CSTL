#include "cstl_stack.h"
#include "cstl_darray.h"
#include "cstl_default_ops.h"
#include <stdlib.h>
#include <string.h>

typedef struct cstl_stack{
  cstl_darray da;
} *cstl_stack;

cstl_stack cstl_stack_create(const size_t size_of_element, 
  const size_t num_of_element, const cstl_ops *ops)
{
  cstl_stack s;

  if ((s = malloc(sizeof(struct cstl_stack))) == NULL)
    return NULL;

  if ((s->da = cstl_darray_create(size_of_element, num_of_element, ops)) == NULL){
    free(s);
    return NULL;
  }

  return s;
}

void cstl_stack_destroy(cstl_stack s)
{
  cstl_darray_destroy(s->da);
  free(s);
}

size_t cstl_stack_get_size(const cstl_stack s)
{
  return cstl_darray_get_size(s->da);
}

int cstl_stack_is_empty(const cstl_stack s)
{
  return cstl_darray_is_empty(s->da);
}

int cstl_stack_push(cstl_stack s, const void *value)
{
  return cstl_darray_push_back(s->da, value);
}

void *cstl_stack_pop(cstl_stack s)
{
  return cstl_darray_pop_back(s->da);
}

void *cstl_stack_top(cstl_stack s)
{
  return cstl_darray_at(s->da, cstl_darray_get_size(s->da) - 1);
}

void cstl_stack_clear(cstl_stack s)
{
  cstl_darray_clear(s->da);
}