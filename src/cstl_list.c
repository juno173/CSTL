#include "cstl_default_ops.h"
#include "cstl_list.h"
#include <stdlib.h>
#include <string.h>

typedef struct cstl_list_node{
  void *content;
  struct cstl_list_node *next;
  struct cstl_list_node *last;
} cstl_list_node;

typedef struct cstl_list_header{
  const cstl_ops *ops;
  size_t size_of_element;
  size_t size;
  struct cstl_list_node *head;
  struct cstl_list_node *tail;
} cstl_list_header;

typedef cstl_list_header *cstl_list;
typedef cstl_list_node *cstl_list_position;

static cstl_list_position cstl_list_create_node(cstl_list l, const void *value)
{
  cstl_list_position p;

  if ((p = malloc(sizeof(cstl_list_node))) == NULL)
    return NULL;

  if ((p->content = malloc(l->size_of_element)) == NULL){
    free(p);
    return NULL;
  }

  if (l->ops->copy){
    if (l->ops->copy(p->content, value) != 0){
      free(p->content);
      free(p);
      return NULL;
    }
  }
  else
    memcpy(p->content, value, l->size_of_element);

  return p;
}

//调用方判断是否能删
//该函数帮忙调整l->size
static void cstl_list_destroy_node_inner(cstl_list l, cstl_list_position p)
{
  if (!p->next && !p->last)
    l->head = l->tail = NULL;
  else if (!p->next){
    p->last->next = NULL;
    l->tail = p->last;
  }
  else if (!p->last){
    p->next->last = NULL;
    l->head = p->next;
  }
  else{
    p->last->next = p->next;
    p->next->last = p->last;
  }

  if (l->ops->destroy)
    l->ops->destroy(p->content);
  free(p->content);
  free(p);
  l->size--;
}

cstl_list cstl_list_create(const size_t size_of_element, const cstl_ops *ops)
{
  cstl_list l;

  if (!ops || size_of_element == 0)
    return NULL;

  if ((l = malloc(sizeof(struct cstl_list_header))) == NULL)
    return NULL;
  l->ops = ops;
  l->size_of_element = size_of_element;
  l->size = 0;
  l->head = l->tail = NULL;
  return l;
}

void cstl_list_destroy(cstl_list l)
{
  cstl_list_position temp;

  for (cstl_list_position p = l->head; p != NULL; p = temp){
    temp = p->next;
    if (l->ops->destroy)
      l->ops->destroy(p->content);
    free(p->content);
    free(p);
  }
  free(l);
}

size_t cstl_list_get_size(const cstl_list l)
{
  return l->size;
}

int cstl_list_is_empty(const cstl_list l)
{
  return l->size == 0;
}

int cstl_list_insert_to_head(cstl_list l, const void *value)
{
  cstl_list_position p;

  if ((p = cstl_list_create_node(l, value)) == NULL)
    return -1;

  if (cstl_list_is_empty(l)){
    l->head = l->tail = p;
    p->next = p->last = NULL;
  }
  else{
    l->head->last = p;
    p->next = l->head;
    l->head = p;
    p->last = NULL;
  }
  l->size++;

  return 0;
}

int cstl_list_insert_to_tail(cstl_list l, const void *value)
{
  cstl_list_position p;

  if ((p = cstl_list_create_node(l, value)) == NULL)
    return -1;

  if (cstl_list_is_empty(l)){
    l->head = l->tail = p;
    p->last = p->next = NULL;
  }
  else{
    l->tail->next = p;
    p->last = l->tail;
    p->next = NULL;
    l->tail = p;
  }
  l->size++;

  return 0;
}

int cstl_list_destroy_head(cstl_list l)
{
  if (cstl_list_is_empty(l))
    return -2;
  
  cstl_list_destroy_node_inner(l, l->head);
  return 0;
}

int cstl_list_destroy_tail(cstl_list l)
{
  if (cstl_list_is_empty(l))
    return -2;
  
  cstl_list_destroy_node_inner(l, l->tail);
  return 0;
}

void *cstl_list_pop_head(cstl_list l)
{
  if (cstl_list_is_empty(l))
    return NULL;

  cstl_list_position p;
  void *content;

  p = l->head;
  if (p->next){
    p->next->last = NULL;
    l->head = p->next;
  }
  else
    l->head = l->tail = NULL;
  
  content = p->content;
  free(p);
  l->size--;
  return content;
}

void *cstl_list_pop_tail(cstl_list l)
{
  if (cstl_list_is_empty(l))
    return NULL;

  cstl_list_position p;
  void *content;

  p = l->tail;
  if (p->last){
    p->last->next = NULL;
    l->tail = p->last;
  }
  else
    l->head = l->tail = NULL;

  content = p->content;
  free(p);
  l->size--;
  return content;
}

cstl_list_position cstl_list_get_head(const cstl_list l)
{
  return l->head;
}

cstl_list_position cstl_list_get_tail(const cstl_list l)
{
  return l->tail;
}

cstl_list_position cstl_list_get_next(const cstl_list_position p)
{
  if (!p)
    return NULL;
  return p->next;
}

cstl_list_position cstl_list_get_last(const cstl_list_position p)
{
  if (!p)
    return NULL;
  return p->last;
}

void *cstl_list_get_element(const cstl_list_position p)
{
  if (!p)
    return NULL;
  return p->content;
}

int cstl_list_insert_before(cstl_list l, cstl_list_position p, const void *value)
{
  if (!p)
    return -2;

  cstl_list_position new_p;

  if ((new_p = cstl_list_create_node(l, value)) == NULL)
    return -1;

  if (l->head == p){
    l->head = new_p;
    new_p->next = p;
    new_p->last = NULL;
    p->last = new_p;
  }
  else{
    p->last->next = new_p;
    new_p->last = p->last;
    new_p->next = p;
    p->last = new_p;
  }
  l->size++;

  return 0;
}

int cstl_list_insert_after(cstl_list l, cstl_list_position p, const void *value)
{
  if (!p)
    return -2;

  cstl_list_position new_p;

  if ((new_p = cstl_list_create_node(l, value)) == NULL)
    return -1;

  if (l->tail == p){
    l->tail = new_p;
    p->next = new_p;
    new_p->last = p;
    new_p->next = NULL;
  }
  else{
    new_p->next = p->next;
    new_p->last = p;
    p->next->last = new_p;
    p->last = new_p;
  }
  l->size++;

  return 0;
}

int cstl_list_destroy_node(cstl_list l, cstl_list_position p)
{
  if (cstl_list_is_empty(l) || !p)
    return -2;

  cstl_list_destroy_node_inner(l, p);
  return 0;
}

cstl_list_position cstl_list_find(const cstl_list l, const void *target,
  int (*cmp)(const void *target, const void *content))
{
  for (cstl_list_position p = l->head; p != NULL; p = p->next)
    if (!cmp(target, p->content))
      return p;
  return NULL;
}

void cstl_list_clear(cstl_list l)
{
  cstl_list_position temp;

  for (cstl_list_position p = l->head; p != NULL; p = temp){
    temp = p->next;
    if (l->ops->destroy)
      l->ops->destroy(p->content);
    free(p->content);
    free(p);
  }

  l->head = l->tail = NULL;
  l->size = 0;
}

cstl_list cstl_list_clone(const cstl_list l)
{
  cstl_list new_l;

  if((new_l = cstl_list_create(l->size_of_element, l->ops)) == NULL)
    return NULL;

  for (cstl_list_position p = l->head; p != NULL; p = p->next)
    if (cstl_list_insert_to_tail(new_l, p->content) != 0){
      cstl_list_destroy(new_l);
      return NULL;
    }

  return new_l;
}

void cstl_list_destroy_if(cstl_list l, int (*judge)(const void *content))
{
  cstl_list_position temp;

  for (cstl_list_position p = l->head; p != NULL; p = temp){
    temp = p->next;
    if (!judge(p->content))
      cstl_list_destroy_node_inner(l, p);
  }
}