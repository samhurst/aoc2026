#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TREE 1
#define TREE_CHAR '#'
#define GROUND 0
#define GROUND_CHAR '.'

#define INVERT(x) (x * -1)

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
   * Find squares by identifying the top left of a square, then look down and
   * backwards to find the bottom left. Take that translation and then look for
   * the top right and then bottom right trees in the same location.
   */
  for (y_i = 0; y_i < y; y_i++) {
    for (x_i = 0; x_i < x; x_i++) {
      if (map[y_i][x_i] == TREE) {
        /* We found a tree ! */
        size_t translation_x, translation_y;
        for (translation_y = 1; translation_y < y - y_i; translation_y++) {
          /* 
           * This horrible for loop checks to make sure we can't go out of
           * bounds of the map array before doing any comparisons so it should
           * exit early and not waste time checking impossible co-ordinates.
           */
          for (translation_x = 0;
               (translation_x <= x_i) && ((x_i + translation_y) < x) &&
               ((x_i + translation_y - translation_x) <= x) &&
               ((y_i + translation_y + translation_x) < y);
               translation_x++) {
            /*
             * Only need to do one check for part one and part two because a
             * x translation can be 0 - i.e. the second tree is straight down,
             * and therefore a grid-aligned square. Anything else at an angle
             * will have a non-zero x translation.
             */
            if ((map[y_i + translation_y][x_i - translation_x] == TREE) &&
                (map[y_i + translation_x][x_i + translation_y] == TREE) &&
                (map[y_i + translation_y + translation_x][x_i + translation_y - translation_x] == TREE)) {
              printf ("Found %sgrid-aligned square at co-ordinates "
                "(%lu,%lu)(%lu,%lu)(%lu,%lu)(%lu,%lu)\n",
                (translation_x == 0)?(""):("non-"), x_i, y_i,
                x_i - translation_x, y_i + translation_y,
                x_i + translation_y, y_i + translation_x,
                x_i + translation_y - translation_x,
                y_i + translation_y + translation_x);
              square_count++;
            }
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
