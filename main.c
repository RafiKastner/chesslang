#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

struct token {
  enum token_kind kind;
  char *value;
};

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

struct lexer {
  char *buffer;
  unsigned int buffer_len;
  unsigned int pos;
  unsigned int read_pos;
  char ch;
};

static char lexer_peek_char(struct lexer *l) {
  if (l->read_pos >= l->buffer_len) {
    return EOF;
  };

  return l->buffer[l->read_pos];
};

// goes to next char as well as returning current char
static char lexer_read_char(struct lexer *l) {
  l->ch = lexer_peek_char(l);

  l->pos = l->read_pos;
  l->read_pos += 1;

  return l->ch;
}

static void skip_whitespaces(struct lexer *l) {
  while (isspace(l->ch)) {
    lexer_read_char(l);
  }
  // add comment skipping here
}

static void lexer_init(struct lexer *l, char *buffer, unsigned int buffer_len) {
  l->buffer = buffer;
  l->buffer_len = buffer_len;
  l->pos = 0;
  l->read_pos = 0;
  l->ch = 0;

  lexer_read_char(l);
}

static struct token extract_long(struct lexer *l, bool skip_first,
                                 int (*check)(int), enum token_kind kind) {
  size_t start = l->pos;
  if (!skip_first) {
    lexer_read_char(l); // label does not include ':' it is defined with
  }
  while (check(l->ch)) {
    lexer_read_char(l);
  }
  size_t vlen = l->pos - start;
  char *value = malloc(vlen + 1);
  if (!value) {
    // handle somehow
  }
  memcpy(value, l->buffer, vlen);
  value[vlen] = '\0';
  return (struct token){.kind = kind, .value = value};
}

static inline bool is_alnum_or_underscore(int ch) {
  return isalnum(ch) || ch == '_';
};

static struct token lexer_next_token(struct lexer *l) {
  skip_whitespaces(l);

  if (l->ch == EOF) {
    lexer_read_char(l);
    return (struct token){.kind = END, .value = NULL};
  } else if (l->ch == '=') {
    lexer_read_char(l);
    return (struct token){.kind = EQUAL, .value = NULL};
  } else if (l->ch == '+') {
    lexer_read_char(l);
    return (struct token){.kind = PLUS, .value = NULL};
  } else if (l->ch == '<') {
    lexer_read_char(l);
    return (struct token){.kind = LESS_THAN, .value = NULL};
  } else if (l->ch == ':') {
    return extract_long(l, true, is_alnum_or_underscore, LABEL);
  } else if (isdigit(l->ch)) {
    return extract_long(l, false, isdigit, INT);
  } else if (isalnum(l->ch) || l->ch == '_') {
    struct token tok = extract_long(l, false, is_alnum_or_underscore, IDENT);
    if (strcmp(tok.value, "input") == 0) {
      return (struct token){.kind = INPUT, .value = NULL};
    } else if (strcmp(tok.value, "output") == 0) {
      return (struct token){.kind = OUTPUT, .value = NULL};
    } else if (strcmp(tok.value, "goto") == 0) {
      return (struct token){.kind = GOTO, .value = NULL};
    } else if (strcmp(tok.value, "if") == 0) {
      return (struct token){.kind = IF, .value = NULL};
    } else if (strcmp(tok.value, "then") == 0) {
      return (struct token){.kind = THEN, .value = NULL};
    } else {
      return tok;
    }
  } else {
    char value = lexer_read_char(l);
    //? idk if this ^ works to return the invalid string
    return (struct token){.kind = INVALID, .value = &value};
  }
}

int main() {
  char *buffer = NULL;

  printf("%s\n", buffer);
};
