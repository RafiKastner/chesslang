#pragma once
#include "ctype.h"

typedef int bool;
#define true 1
#define false 0

enum type {
  TOKEN,
  int_t,
};

enum token_kind {
  IDENT, // identifier
  LABEL,
  INT,
  INPUT,
  OUTPUT,
  GOTO,
  IF,
  THEN,
  EQUAL,
  PLUS,
  LESS_THAN,
  INVALID,
  END,
};

struct DynamicArray {
  struct token *items;
  size_t count;
  size_t capacity;
  enum type type;
};

struct slice {
  char *start; // ptr to start in buffer
  size_t length;
};

struct token {
  enum token_kind kind;
  struct slice value;
};

struct lexer {
  char *buffer;
  unsigned int buffer_len;
  unsigned int pos;
  unsigned int read_pos;
  char ch;
};
