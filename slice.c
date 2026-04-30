#pragma once

#include "defs.h"
#include "stdio.h"

static int slicecmp(const struct slice *sl1, const struct slice *sl2) {
  for (int i = 0; i < sl1->length; i++) {
    if (sl1->start[i] != sl2->start[i]) {
      return 0;
    }
  }
  return sl1->length == sl2->length;
}

// Returns 1 for exact char match (not ptr address), otherwise 0
static int slicecmp_str(const struct slice *sl, const char *str) {
  for (int i = 0; i < sl->length; i++) {
    if (sl->start[i] != str[i]) {
      return 0;
    }
  }
  return str[sl->length] == '\0';
}

// TODO static char[] slice_to_str(const struct slice *sl) {}
static void slicecpy_str(const struct slice *sl, char *str) {
  for (int i = 0; i < sl->length; i++) {
    str[i] = *(sl->start + i);
  }
  str[sl->length] = '\0';
}

// print slice -- refactor when do slice_to_str
static void printslice(const struct slice *sl) {
  for (int i = 0; i < sl->length; i++) {
    printf("%c", sl->start[i]);
  }
}

static int issliceempty(const struct slice *sl) {
  return (sl->start == NULL && sl->length == 0);
}
