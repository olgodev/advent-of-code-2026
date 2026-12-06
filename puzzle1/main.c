#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "../common/TextFile.h"

int multiply_three(int *array);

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

  int *lowFreq = calloc(maxNumber + 1, sizeof *frequency);
  memcpy(lowFreq, frequency, sizeof *lowFreq * (maxNumber + 1));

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

  int *lowThree = calloc(3, sizeof *lowThree);

  for (int i = 0; i < 3; i++) {
    int contender = INT_MAX;
    int contenderIndex = -1;

    for (int j = 0; j < maxNumber + 1; j++) {
      if (lowFreq[j] < contender && lowFreq[j] != 0) {
        contender = lowFreq[j];
        contenderIndex = j;
      }
    }
    
    lowThree[i] = contenderIndex;
    lowFreq[contenderIndex] = INT_MAX;
  }

  // int hiProduct = 1;
  // for (int i = 0; i < 3; i++) {
  //   printf("top %d: %d\n", i, topThree[i]);
  //   hiProduct *= topThree[i];
  // }

  int hiProduct = multiply_three(topThree);
  int loProduct = multiply_three(lowThree);

  printf("HI SOLUTION: %d\n", hiProduct);
  printf("LO SOLUTION: %d\n", loProduct);

  free(lowThree);
  free(lowFreq);
  free(topThree);
  free(frequency);
  textfile_free(tf);
  return 0;
}

int multiply_three(int *array) {
  int product = 1;
  for (int i = 0; i < 3; i++) {
    printf("#%d: %d\n", i, array[i]);
    product *= array[i];
  }

  return product;
}
