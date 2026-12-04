#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test_works (const char *barcode, int barcode_size, int pattern_size)
{
  char pattern[pattern_size];
  int p_i = 0, b_i = 0;

  memcpy (pattern, barcode, pattern_size);

  for (b_i = 0; b_i < barcode_size; b_i++) {
    if ((pattern[p_i] != '?') && (pattern[p_i] != barcode[b_i]) && ((barcode[b_i] != '?'))) {
      return b_i;
    }
    if ((pattern[p_i] == '?' && barcode[b_i] != '?')) {
      /* 
       * If the barcode doesn't have a wild, update the copy of the pattern to
       * make sure it still applies when it loops.
       */
      pattern[p_i] = barcode[b_i];
    }
    if (++p_i >= pattern_size) p_i=0;
  }
  return b_i;
}

enum {
  COLOUR_R = 0x1,
  COLOUR_O = 0x2,
  COLOUR_Y = 0x4,
  COLOUR_G = 0x8,
  COLOUR_B = 0x10,
  COLOUR_V = 0x20
};

int calculate_shortest_instructions (const char *input, int len)
{
  int i, count = 0, colour_seen = 0;

  /*
   * Do this separately as a cheap exit - if there's only ever a single colour,
   * the answer is always 1. No colours at all and just wilds will also give an
   * answer of 1 because any colour will work.
   */
  for (i = 0; i < len; i++) {
    switch (input[i]) {
      case 'r': colour_seen |= COLOUR_R; break;
      case 'o': colour_seen |= COLOUR_O; break;
      case 'y': colour_seen |= COLOUR_Y; break;
      case 'g': colour_seen |= COLOUR_G; break;
      case 'b': colour_seen |= COLOUR_B; break;
      case 'v': colour_seen |= COLOUR_V; break;
    }
  }

  while (colour_seen) {
    if (colour_seen & 0x1) count++;
    colour_seen >>= 1;
  }

  if (count < 2) {
    i = 1;
  } else {
    for (i = 1; i <= len; i++) {
      int matched = test_works (input, len, i);
      if (matched == len) break;
    }
  }

  printf ("Minimum length for input %.*s%s %d\n", (len > 30)?(30):(len), input,
    (len > 30)?("... "):(""), i);

  return i;
}

int main (int argc, char *argv[])
{
  FILE *fp;
  char *line = NULL;
  ssize_t read;
  size_t len = 0;

  int i;
  char *input;
  int input_len = 0;

  int part_one_answer = 0;

  if (argc != 2) {
    fprintf (stderr, "Usage: %s barcode-list\n", argv[0]);
    return -1;
  }

  fp = fopen (argv[1], "r");
  if (fp == NULL) {
    return -2;
  }

  printf ("===== PART ONE =====\n");

  while ((read = getline (&line, &len, fp)) != -1) {
    for (i = 0; i < read; i++) {
      /* While doing part one, calculate the buffer we'll need for part two */
      if ((line[i] >= 98 /* b */ && line[i] <= 121 /* y */) || line[i] == '?') {
        input_len++;
      } else {
        break;
      }
    }
    part_one_answer += calculate_shortest_instructions (line, i);
  }

  printf ("===== PART ONE ANSWER: %d =====\n\n", part_one_answer);

  input = (char *) malloc (sizeof (char) * (input_len + 1));
  if (input == NULL) return -1;

  rewind (fp);

  printf ("===== PART TWO =====\n");

  input_len = 0;

  while ((read = getline (&line, &len, fp)) != -1) {
    for (i = 0; i < read; i++) {
      if ((line[i] >= 98 && line[i] <= 121) || line[i] == '?') {
        input[input_len] = line[i];
        input_len++;
      }
    }
  }

  printf ("===== PART TWO ANSWER: %d =====\n",
    calculate_shortest_instructions (input, input_len));

  free (input);
  fclose (fp);
  return 0;        
}
