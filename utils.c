#pragma once

#include "defs.h"
#include "slice.c"
#include <stdio.h>

#define LEN(arr) (sizeof(arr) / sizeof(arr[0]))

const char *show_token_kind(enum token_kind kind) {
  switch (kind) {
  case IDENT:
    return "ident";
  case LABEL:
    return "label";
  case INT:
    return "int";
  case INPUT:
    return "input";
  case OUTPUT:
    return "output";
  case GOTO:
    return "goto";
  case IF:
    return "if";
  case THEN:
    return "then";
  case EQUAL:
    return "equal";
  case PLUS:
    return "plus";
  case LESS_THAN:
    return "less_than";
  case INVALID:
    return "invalid";
  case END:
    return "end";
  }
}

void print_token(struct token *tok) {
  const char *kind = show_token_kind(tok->kind);
  printf("%s", kind);
  if (!issliceempty(&tok->value)) {
    printf(" (");
    printslice(&tok->value);
    printf(")");
  }
  printf("\n");
}

static int isalpha_(int ch) {
  const char lower[] = "abcdefghijklmnopqrstuvxwyz";
  const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  for (int i = 0; i < LEN(lower); i++) {
    if (ch == lower[i]) {
      return true;
    }
  }
  for (int i = 0; i < LEN(upper); i++) {
    if (ch == upper[i]) {
      return true;
    }
  }
  return false;
}

static int isdigit_(char i) {
  const char digits[] = "0123456789";
  for (int i = 0; i < LEN(digits); i++) {
    if (i == digits[i]) {
      return true;
    }
  }
  return false;
}

static inline bool is_alnum_or_underscore(int ch) {
  return isalnum(ch) || ch == '_';
};
