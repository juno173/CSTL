#include "cstl_hashmap.h"
#include "cstl_default_ops.h"
#include <stdlib.h>
#include <string.h>

typedef struct cstl_node{
  unsigned char *data;
  struct cstl_node *next;
} *cstl_node;
typedef struct cstl_hashmap{
  cstl_node *array;
  size_t capacity;
  size_t size;
  size_t size_of_key;
  size_t size_of_value;
  const cstl_ops *ops_of_key;
  const cstl_ops *ops_of_value;
} *cstl_hashmap;

static size_t cstl_next_p(const size_t num)
{
  size_t count = num;

A:
  for (int i = 2; i * i <= count; i++)
    if (count % i == 0){
      count++;
      goto A;
    }
  
  return count;
}

static size_t cstl_hash(const cstl_hashmap hm, const size_t num)
{
  return num % hm->capacity;
}

static void *cstl_get_key(const cstl_node p)
{
  return p->data;
}

static void *cstl_get_value(const cstl_hashmap hm, const cstl_node p)
{
  return p->data + hm->size_of_key;
}

//默认rehash至两倍
static cstl_hashmap cstl_rehash(cstl_hashmap hm, const size_t capacity)
{
  size_t new_capacity, hashnum;
  cstl_hashmap new_hm;
  cstl_node temp;

  new_capacity = cstl_next_p(capacity);
  if ((new_hm = cstl_hashmap_create(hm->size_of_key, hm->size_of_value, 
    new_capacity, hm->ops_of_key, hm->ops_of_value)) == NULL)
    return NULL;

  for (size_t i = 0; i < hm->capacity; i++){
    for (cstl_node p = hm->array[i]; p != NULL; p = temp){
      temp = p->next;
      hashnum = cstl_hash(new_hm, new_hm->ops_of_key->hash(cstl_get_key(p)));
      p->next = new_hm->array[hashnum];
      new_hm->array[hashnum] = p;
    }
    hm->array[i] = NULL;
  }

  new_hm->size = hm->size;
  cstl_hashmap_destroy(hm);
  return new_hm;
}

cstl_hashmap cstl_hashmap_create(const size_t size_of_key, const size_t size_of_value, 
  const size_t capacity, const cstl_ops *ops_of_key, const cstl_ops *ops_of_value)
{
  cstl_hashmap hm;

  if (size_of_key == 0 || size_of_value == 0 || capacity == 0 ||
    !ops_of_key || !ops_of_value)
    return NULL;

  if ((hm = malloc(sizeof(struct cstl_hashmap))) == NULL)
    return NULL;

  hm->capacity = cstl_next_p(capacity);
  hm->size = 0;
  hm->ops_of_key = ops_of_key;
  hm->ops_of_value = ops_of_value;
  hm->size_of_key = size_of_key;
  hm->size_of_value = size_of_value;

  if ((hm->array = malloc(sizeof(cstl_node) * hm->capacity)) == NULL){
    free(hm);
    return NULL;
  }

  for (size_t i = 0; i < hm->capacity; i++)
    hm->array[i] = NULL;
  
  return hm;
}

void cstl_hashmap_destroy(cstl_hashmap hm)
{
  cstl_node temp;

  for (size_t i = 0; i < hm->capacity; i++)
    for (cstl_node p = hm->array[i]; p != NULL; p = temp){
      temp = p->next;
      if (hm->ops_of_key->destroy)
        hm->ops_of_key->destroy(cstl_get_key(p));
      if (hm->ops_of_value->destroy)
        hm->ops_of_value->destroy(cstl_get_value(hm, p));
      free(p->data);
      free(p);
    }
  
  free(hm->array);
  free(hm);
}

void cstl_hashmap_clear(cstl_hashmap hm)
{
  cstl_node temp;

  for (size_t i = 0; i < hm->capacity; i++){
    for (cstl_node p = hm->array[i]; p != NULL; p = temp){
      temp = p->next;
      if (hm->ops_of_key->destroy)
        hm->ops_of_key->destroy(cstl_get_key(p));
      if (hm->ops_of_value->destroy)
        hm->ops_of_value->destroy(cstl_get_value(hm, p));
      free(p->data);
      free(p);
    }
    hm->array[i] = NULL;
  }
  hm->size = 0;
}

size_t cstl_hashmap_get_size(const cstl_hashmap hm)
{
  return hm->size;
}

size_t cstl_hashmap_get_capacity(const cstl_hashmap hm)
{
  return hm->capacity;
}

int cstl_hashmap_is_empty(const cstl_hashmap hm)
{
  return hm->size == 0;
}

int cstl_hashmap_write(cstl_hashmap *p_of_hm, const void *key, const void *value)
{
  size_t hashnum;
  cstl_hashmap hm, temp;
  cstl_node p, new, prev = NULL;

  hm = *p_of_hm;
  hashnum = cstl_hash(hm, (hm->ops_of_key->hash(key)));
  for(p = hm->array[hashnum]; p != NULL; prev = p, p = p->next){
    if (!hm->ops_of_key->cmp(cstl_get_key(p), key)){
      if (!hm->ops_of_value->cmp(cstl_get_value(hm, p), value)){
        return 0;
      }
      else{
        if (hm->ops_of_value->destroy){
          hm->ops_of_value->destroy(cstl_get_value(hm, p));
          if (hm->ops_of_value->copy(cstl_get_value(hm, p), value) != 0){
            if (hm->ops_of_key->destroy)
              hm->ops_of_key->destroy(cstl_get_key(p));
            if (!prev)
              hm->array[hashnum] = p->next;
            else
              prev->next = p->next;
            free(p->data);
            free(p);
            hm->size--;
            return -1;
          }
        }
        else
          memcpy(cstl_get_value(hm, p), value, hm->size_of_value);

        return 0;
      }
    }
  }

  if ((new = malloc(sizeof(struct cstl_node))) == NULL)
    return -1;
  if ((new->data = malloc(hm->size_of_key + hm->size_of_value)) == NULL){
    free(new);
    return -1;
  }
  if (hm->ops_of_key->copy){
    if(hm->ops_of_key->copy(cstl_get_key(new), key) != 0){
      free(new->data);
      free(new);
      return -1;
    }
  }
  else
    memcpy(cstl_get_key(new), key, hm->size_of_key);
  if (hm->ops_of_value->copy){
    if(hm->ops_of_value->copy(cstl_get_value(hm, new), value) != 0){
      if (hm->ops_of_key->destroy)
        hm->ops_of_key->destroy(cstl_get_key(new));
      free(new->data);
      free(new);
      return -1;
    }
  }
  else
    memcpy(cstl_get_value(hm, new), value, hm->size_of_value);
  
  p = hm->array[hashnum];
  hm->array[hashnum] = new;
  new->next = p;
  hm->size++;

  if (hm->size >= hm->capacity){
    if ((temp = cstl_rehash(hm, hm->capacity * 2)) == NULL)
      return -1;
    *p_of_hm = temp;
  }
  return 0;
}

void *cstl_hashmap_find(const cstl_hashmap hm, const void *key)
{
  size_t hashnum;
  cstl_node p;

  hashnum = cstl_hash(hm, (hm->ops_of_key->hash(key)));
  for(p = hm->array[hashnum]; p != NULL; p = p->next)
    if (!hm->ops_of_key->cmp(cstl_get_key(p), key))
      return cstl_get_value(hm, p);
  
  return NULL;
}

void cstl_hashmap_erase(cstl_hashmap hm, const void *key)
{
  size_t hashnum;
  cstl_node p, prev = NULL;

  hashnum = cstl_hash(hm, (hm->ops_of_key->hash(key)));
  for(p = hm->array[hashnum]; p != NULL; prev = p, p = p->next)
    if (!hm->ops_of_key->cmp(cstl_get_key(p), key)){
      if (hm->ops_of_key->destroy)
        hm->ops_of_key->destroy(cstl_get_key(p));
      if (hm->ops_of_value->destroy)
        hm->ops_of_value->destroy(cstl_get_value(hm, p));
      if (!prev)
        hm->array[hashnum] = p->next;
      else
        prev->next = p->next;
      free(p->data);
      free(p);
      hm->size--;
      break;
    }
}

int cstl_hashmap_foreach(const cstl_hashmap hm, 
  int (*f)(const void *key, const void *value, void *extra), void *extra)
{
  int flag;

  for (size_t i = 0; i < hm->capacity; i++)
    for (cstl_node p = hm->array[i]; p != NULL; p = p->next)
      if ((flag = f(cstl_get_key(p), cstl_get_value(hm, p), extra)) != 0)
        return flag;

  return 0;
}

cstl_hashmap cstl_hashmap_clone(const cstl_hashmap hm)
{
  cstl_hashmap new_hm;

  if ((new_hm = cstl_hashmap_create(hm->size_of_key, hm->size_of_value, 
    hm->capacity, hm->ops_of_key, hm->ops_of_value)) == NULL)
    return NULL;

  for (size_t i = 0; i < hm->capacity; i++)
    for (cstl_node p = hm->array[i]; p != NULL; p = p->next)
      if (cstl_hashmap_write(&new_hm, cstl_get_key(p), cstl_get_value(hm, p)) != 0){
        cstl_hashmap_destroy(new_hm);
        return NULL;
      }

  return new_hm;
}

int cstl_hashmap_reserve(cstl_hashmap *p_of_hm, const size_t num)
{
  cstl_hashmap hm, temp;

  hm = *p_of_hm;
  if (num < hm->size)
    return -3;

  if ((temp = cstl_rehash(hm, num)) == NULL)
    return -1;
  *p_of_hm = temp;
  return 0;
}