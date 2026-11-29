#include "cstl_default_ops.h"
#include <stdlib.h>
#include <string.h>

//int_ops函数
static int cstl_int_cmp(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;

  return (x > y) - (x < y);
}

static size_t cstl_int_hash(const void *value)
{
  return *(const int *)value;
}

//int_ops定义
static const cstl_ops int_ops = {
  .cmp = cstl_int_cmp, 
  .hash = cstl_int_hash,
};

const cstl_ops *cstl_int_ops(void)
{
  return &int_ops;
}


//str_ops函数
static int cstl_str_cmp(const void *a, const void *b)
{
  const char *x = *(const char **)a, *y = *(const char **)b;

  return strcmp(x, y);
}

static size_t cstl_str_hash(const void *value)
{
  const unsigned char *p = (const unsigned char *)*(const char **)value;
  size_t h = sizeof(size_t) == 8 
            ? (size_t)14695981039346656037ULL 
            : (size_t)2166136261U;

  while (*p){
    h ^= *p++;
    h *= sizeof(size_t) == 8 ? (size_t)1099511628211ULL : (size_t)16777619U;
  }

  return h;
}

static int cstl_str_copy(void *address, const void *value)
{
  const char *str_old = *(const char **)value;
  char *str_new;

  if ((str_new = malloc(strlen(str_old) + 1)) == NULL)
    return -1;

  strcpy(str_new, str_old);
  *(char **)address = str_new;

  return 0;
}

static void cstl_str_destroy(void *adress)
{
  free(*(char **)adress);
  *(char **)adress = NULL;
}

//str_ops定义
static const cstl_ops str_ops = {
  .cmp = cstl_str_cmp,
  .hash = cstl_str_hash,
  .copy = cstl_str_copy,
  .destroy = cstl_str_destroy,
};

const cstl_ops *cstl_str_ops(void)
{
  return &str_ops;
}