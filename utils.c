#include "defs.h"
#include <stdio.h>

#define LEN(arr) (sizeof(arr) / sizeof(arr[0]))

const char *show_token(enum token_kind kind) {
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

// only exact matches
// retuns true/false
static int slicecmp_str(const struct slice *sl, const char *str) {
  for (int i = 0; i < sl->length; i++) {
    if (sl->start[i] != str[i]) {
      return 0;
    }
  }
  return str[sl->length] == '\0';
}

static int slicecmp(const struct slice *sl1, const struct slice *sl2) {
  for (int i = 0; i < sl1->length; i++) {
    if (sl1->start[i] != sl2->start[i]) {
      return 0;
    }
  }
  return sl1->length == sl2->length;
}

// TODO static char[] slice_to_str(const struct slice *sl) {}

// print slice -- refactor when do slice_to_str
static void printslice(const struct slice *sl) {
  for (int i = 0; i < sl->length; i++) {
    printf("%c", sl->start[i]);
  }
}
