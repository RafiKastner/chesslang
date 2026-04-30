#pragma once

#include "defs.h"
#include <stddef.h>
#include <stdlib.h>

#define BASE_CAPACITY 256

#define DEFINE_ARRAY(name, T)                                                  \
  struct name##Array {                                                         \
    T *items;                                                                  \
    size_t count;                                                              \
    size_t capacity;                                                           \
  };                                                                           \
  void name##ArrayInit(struct name##Array *arr) {                              \
    arr->items = (T *)malloc(BASE_CAPACITY * sizeof(T));                       \
    arr->count = 0;                                                            \
    arr->capacity = BASE_CAPACITY;                                             \
  }                                                                            \
  void Append##name(struct name##Array *arr, T item) {                         \
    if (arr->count >= arr->capacity) {                                         \
      if (arr->capacity == 0) {                                                \
        arr->capacity = BASE_CAPACITY;                                         \
      } else {                                                                 \
        arr->capacity *= 2;                                                    \
      }                                                                        \
      arr->items = realloc(arr->items, arr->capacity * sizeof(*arr->items));   \
    }                                                                          \
    arr->items[arr->count++] = item;                                           \
  }

DEFINE_ARRAY(Token, struct token);
DEFINE_ARRAY(Char, char);
