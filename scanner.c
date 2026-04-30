#include "defs.h"
#include "dynamic.c"
#include "slice.c"
#include "utils.c"
#include <stdio.h>

/* BASIC MOVEMENTS */
static char peek(struct lexer *l) {
  if (l->read_pos >= l->buffer_len) {
    return EOF;
  };

  return l->buffer[l->read_pos];
};

// goes to next char as well as returning current char
static char read(struct lexer *l) {
  l->ch = peek(l);

  l->pos = l->read_pos;
  l->read_pos++;

  return l->ch;
}

// skip whitespaces
static void skip(struct lexer *l) {
  while (isspace(l->ch)) {
    read(l);
  }
  // add comment skipping here
}

/* INIT */
static void lexer_init(struct lexer *l, char *buffer, unsigned int buffer_len) {
  l->buffer = buffer;
  l->buffer_len = buffer_len;
  l->pos = 0;
  l->read_pos = 0;
  l->ch = 0;

  read(l);
}

// Extract strings
struct slice extract(struct lexer *l, bool skip_first, int (*check)(int)) {
  int start = l->pos;
  if (!skip_first) {
    read(l); // label does not include ':' it is defined with
  }
  while (check(l->ch)) { // does this read a char too far forward when it ends?
                         // should we peek instead?
    read(l);
  }
  size_t vlen = l->pos - start;
  return (struct slice){.start = l->buffer + start, .length = vlen};
  // start ptr offset of buffer ptr
}

/* Return next token */
static struct token next_token(struct lexer *l) {
  skip(l);
  switch (l->ch) {
  case ('\0'):
    read(l);
    return (struct token){.kind = END};
  case ('='):
    read(l);
    return (struct token){.kind = EQUAL};
  case ('+'):
    read(l);
    return (struct token){.kind = PLUS};
  case ('<'):
    read(l);
    return (struct token){.kind = LESS_THAN};
  case (':'):
    read(l);
    return (struct token){.kind = LABEL,
                          .value = extract(l, true, is_alnum_or_underscore)};
  default:
    if (isdigit(l->ch)) {
      struct slice value = extract(l, false, isdigit);
      return (struct token){.kind = INT, .value = value};
    } else if (is_alnum_or_underscore(l->ch)) {
      struct slice word = extract(l, false, is_alnum_or_underscore);
      if (slicecmp_str(&word, "input")) {
        return (struct token){.kind = INPUT};
      } else if (slicecmp_str(&word, "output")) {
        return (struct token){.kind = OUTPUT};
      } else if (slicecmp_str(&word, "goto")) {
        return (struct token){.kind = GOTO};
      } else if (slicecmp_str(&word, "if")) {
        return (struct token){.kind = IF};
      } else if (slicecmp_str(&word, "then")) {
        return (struct token){.kind = THEN};
      } else {
        return (struct token){.kind = IDENT, .value = word};
      };
    } else {
      struct slice value = {.start = &l->buffer[l->pos], .length = 1};

      //? idk if this ^ works to return the invalid string
      return (struct token){.kind = INVALID, .value = value};
    };
  }
}

int tokenize(char *buffer, unsigned int length, struct TokenArray *tokens) {
  struct lexer lexer;
  lexer_init(&lexer, buffer, length);
  struct token tok;
  do {
    tok = next_token(&lexer);
    // print_token(&tok);
    AppendToken(tokens, tok);
  } while (tok.kind != END);

  return 0;
}
