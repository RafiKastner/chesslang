#pragma once
#include "ctype.h"

typedef int bool;
#define true 1
#define false 0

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

struct slice {
  const char *const start; // ptr to start in buffer
  const size_t length;
};

struct token {
  enum token_kind kind;
  struct slice val;
};

struct lexer {
  char *buffer;
  unsigned int buffer_len;
  unsigned int pos;
  unsigned int read_pos;
  char ch;
};
