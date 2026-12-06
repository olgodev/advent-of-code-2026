#include <stdio.h>
#include "../common/TextFile.h"

static char* waypoints = "roygbv";

int traverse(char from, char to);

int main() {
  printf("getting input\n");
  TextFile *tf = textfile_load("input.txt");

  if (tf == NULL)
    return 1;

  printf("got file with %d lines\n", tf->count);
  char currentChar = 'r';
  int distance = 0;
  for (int i = 0; i < tf->count; i++) {
    int j = 0;
    printf("line: %d\n", i);
    // for each character in line
    while (tf->lines[i][j] != '\0' && tf->lines[i][j] != '\n') {
      printf("column: %d\n", j);
      // get count until next character
      int distanceToCharacter = traverse(currentChar, tf->lines[i][j]);
      
      // add count to distance
      distance += distanceToCharacter;
      currentChar = tf->lines[i][j];
      j++;
    }
  }

  printf("distance: %d\n", distance);
  textfile_free(tf);
}

int traverse(char from, char to) {
  // find current char
  printf("from %c to %c\n", from, to);
  int i = 0;
  bool currentCharFound = false;
  while (from != '\0' && !currentCharFound) {
    // printf("waypoint index: %d\n", i);
    if (from == waypoints[i])
      currentCharFound = true;

    i++;
    if (i >= 6)
      i = 0;
  }

  // loop to next char
  int distance = 1;
  while (waypoints[i] != to) {
    distance++;
    i++;

    if (i == 6)
      i = 0;
  }

  printf("distance from %c to %c: %d\n", from, to, distance);
  return distance;
}

