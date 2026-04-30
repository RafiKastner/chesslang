#include "defs.h"
// #include "scanner.c"
//  #inlucde <ctype.h>  // isspace -- can rewrite, same for isalnum
#include <stdio.h> //output -- that'll be hard but posssible
// #include <string.h> //strcmp -- compare string char
#include "scanner.c"

int main() {
  int buff_size = 256 * 16;
  FILE *fptr = fopen("example.txt", "r");
  if (fptr == NULL) {
    perror("Erorr: Not able to open file.");
    return 1;
  }

  struct CharArray buffer;
  CharArrayInit(&buffer);
  char linebuff[buff_size];

  int ch;
  while ((ch = getc(fptr)) != EOF) {
    AppendChar(&buffer, (char)ch);
  }
  AppendChar(&buffer, '\0');
  fclose(fptr);

  struct TokenArray tokens;
  TokenArrayInit(&tokens);
  tokenize(buffer.items, buff_size, &tokens);
  for (int i = 0; i < tokens.count; i++) {
    print_token(&tokens.items[i]);
  }
  return 0;
};
