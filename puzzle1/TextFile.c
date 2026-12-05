#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TextFile.h"

TextFile *textfile_load(char const *path) {
  FILE *f = fopen(path, "r");

  if (f == NULL) {
    perror(path);
    return NULL;
  }

  TextFile *tf = malloc(sizeof *tf);
  if (tf == NULL)
    return NULL;

  tf->count = 0;
  char line[256];
  while (fgets(line, sizeof line, f)) {
    tf->count++;
  }
  
  tf->lines = malloc(tf->count * sizeof tf->lines);
  if (tf->lines == NULL) {
    perror("tf->lines");
    return NULL;
  }

  rewind(f);
  int i = 0;
  while (fgets(line, sizeof line, f)) {
    char* copy = strdup(line);
    tf->lines[i] = copy;
    i++;
  }

  fclose(f);
  return tf;
}

void textfile_free(TextFile *tf) {
  for(int i = 0; i < tf->count; i++) {
    free(tf->lines[i]);
  }
  free(tf->lines);
  free(tf);
}
