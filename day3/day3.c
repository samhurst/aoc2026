#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TREE 1
#define TREE_CHAR '#'
#define GROUND 0
#define GROUND_CHAR '.'

int main (int argc, char *argv[])
{
  FILE *fp;
  ssize_t read;
  uint8_t **map;

  char *line = NULL;
  size_t len = 0;
  int rv = 0;
  size_t x = 0, y = 0, x_i, y_i;
  size_t square_count = 0;

  if (argc != 2) {
    fprintf (stderr, "Usage: %s map-file\n", argv[0]);
    return -1;
  }

  fp = fopen (argv[1], "r");
  if (fp == NULL) return -2;

  /* First, calculate the size of the map from the width and number of lines */
  while ((read = getline (&line, &len, fp)) != -1) {
    y++;
    while (line[read] == '\0' || line[read] == '\r' || line[read] == '\n') {
      /* Get rid of null terminator and newlines */
      read--;
    }
    if (x != 0 && ((size_t) read) + 1 != x) {
      fprintf (stderr, "WARNING: Line lengths don't match: expected %lu, "
        "got %lu\n on line %lu", x, read, y);
    }
    x = read + 1;
    free (line);
    line = NULL;
    len = 0;
  }
  free (line);
  line = NULL;

  printf("Map size %lu, %lu\n", x, y);

  map = (uint8_t **) malloc (sizeof (uint8_t *) * y);
  if (map == NULL) {
    rv = -3;
    goto close_file;
  }

  memset (map, 0, y * sizeof(uint8_t));

  /* Obligatory geordie joke about y_i man here */
  for (y_i = 0; y_i < y; y_i++) {
    map[y_i] = (uint8_t *) malloc (sizeof (uint8_t) * x);
    if (map[y_i] == NULL) {
      goto free_map;
    }
  }

  rewind (fp);
  y_i = 0;

  /* Fill the map */
  while ((read = getline (&line, &len, fp)) != -1) {
    for (x_i = 0; x_i < x; x_i++) {
      switch (line[x_i]) {
        case TREE_CHAR: map[y_i][x_i] = TREE; break;
        case GROUND_CHAR: map[y_i][x_i] = GROUND; break;
        default: fprintf(stderr, "Not a tree nor a ground tile? [%c] at "
          "position %lu, %lu\n", line[x_i], x_i, y_i);
      }
    }
    y_i++;
  }

  /* 
   * Find squares by identifying a new top left candidate, then counting along
   * n to the next tree in the x axis and comparing if there's also a tree at
   * +n in the y axis, then another +n x and +n y.
   *
   * BUT each tree MAY be the start of more than one square, so keep looking!
   */
  for (y_i = 0; y_i < y; y_i++) {
    for (x_i = 0; x_i < x; x_i++) {
      if (map[y_i][x_i] == TREE) {
        size_t offset;
        /* Look for next tree in the X axis */
        for (offset = 1; offset < x - x_i; offset++) {
          /*
           * Check to make sure it's actually possible to still make a square
           * at this point, and if not exit early to save some time and also to
           * make sure we don't run off the end of the array.
           */
          if (y_i + offset >= y) break;

          if ((map[y_i][x_i + offset] == TREE) &&
              (map[y_i + offset][x_i] == TREE) &&
              (map[y_i + offset][x_i + offset] == TREE)) {
           square_count++;
          }
        }
      }      
    }
  }

  printf ("Number of squares found: %lu\n", square_count);

free_map:
  for (y_i = 0; y_i < y; y_i++) {
    if (map[y_i] != NULL) {
      free (map[y_i]);
    }
  }
  free (map);

close_file:
  fclose (fp);

  return rv;
}
