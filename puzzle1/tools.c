#include "tools.h"
#include <string.h>

void sort(int const *array, int length, int *out) {
  bool complete = false;
  memcpy(out, array, length * sizeof *array);

  while (!complete) {
    for (int i = 0; i < length; i++) {
      complete = true;
      if (array[i] < array[i + 1]) {
        int temp = array[i];
        out[i] = array[i + 1];
        out[i + 1] = temp;
        complete = false;
      }
    }
  }
}
