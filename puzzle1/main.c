#include <stdio.h>
#include <stdlib.h>
#include "TextFile.h"

int main() {
  TextFile *tf = textfile_load("inputs.txt");

  if (tf == NULL)
    return 1;

  int maxNumber = 0;
  for (int i = 0; i < tf->count; i++) {
    int num = atoi(tf->lines[i]);

    if (num > maxNumber)
      maxNumber = num;
  }

  printf("total lines: %d\n", tf->count);
  printf("Max number: %d\n", maxNumber);

  int *frequency = calloc(maxNumber + 1, sizeof *frequency);
  if (frequency == NULL) {
    perror("calloc");
    return 1;
  }

  for (int i = 0; i < tf->count; i++) {
    int num = atoi(tf->lines[i]);

    frequency[num]++;
  }

  for (int i = 0; i < maxNumber; i++) {
    if (frequency[i] > 0)
      printf("%d: %d\n", i, frequency[i]);
  }

  int *topThree = calloc(3, sizeof *topThree);

  for (int i = 0; i < 3; i++) {
    int contender = 0;
    int contenderIndex = -1;

    for (int j = 0; j < maxNumber + 1; j++) {
      if (frequency[j] > contender) {
        contender = frequency[j];
        contenderIndex = j;
      }
    }
    
    topThree[i] = contenderIndex;
    frequency[contenderIndex] = 0;
  }

  int product = 1;
  for (int i = 0; i < 3; i++) {
    printf("top %d: %d\n", i, topThree[i]);
    product *= topThree[i];
  }

  printf("SOLUTION: %d", product);

  free(topThree);
  textfile_free(tf);
  free(frequency);
  return 0;
}

