#include <stdio.h>

int test_pattern_loop (const char *pattern, const size_t pattern_len,
  const char *barcode, const size_t barcode_len)
{
  size_t barcode_i, pattern_i = 0;

  for (barcode_i = 0; barcode_i < barcode_len; barcode_i++) {
    if (barcode[barcode_i] != '?' && barcode[barcode_i] != pattern[pattern_i]) {
      switch (barcode[barcode_i]) {
        case 'r':
        case 'o':
        case 'y':
        case 'g':
        case 'b':
        case 'v': break;
        default: fprintf (stderr, "Unknown character: %c\n", barcode[barcode_i]);
      }
      return -1;
    }
    if (++pattern_i >= pattern_len) {
      pattern_i = 0;
    }
  }

  return 0;
}

/*
 * Re-entrant function that returns non-zero when it's brute-forced the pattern
 * to something that works.
 */
int try_character (char *pattern, size_t offset,
  const char *barcode, const size_t barcode_len)
{
  char colours[] = "roygbv";
  int i, len, shortest_len = barcode_len;

  if (offset >= barcode_len) return -1;

  if (barcode[offset] == '?') {
    for (i = 0; i < 6; i++) {
      pattern[offset] = colours[i];
      if (test_pattern_loop (pattern, offset+1, barcode, barcode_len) == 0) {
        /* Found a match, return the length */
        return offset + 1;
      }
      len = try_character (pattern, offset+1, barcode, barcode_len);
      if (len < shortest_len) {
        shortest_len = len;
      }
    }

    return shortest_len;
  } 
  pattern[offset] = barcode[offset];
  if (test_pattern_loop (pattern, offset+1, barcode, barcode_len) == 0) {
    return offset+1;
  }
  return try_character (pattern, offset+1, barcode, barcode_len);
}

enum {
  PATTERN_R = 0x1,
  PATTERN_O = 0x2,
  PATTERN_Y = 0x4,
  PATTERN_G = 0x8,
  PATTERN_B = 0x10,
  PATTERN_V = 0x20,
  PATTERN_WILD = 0x40
};

int main (int argc, char *argv[])
{
  FILE *fp;
  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  int num_instructions = 0;

  if (argc != 2) {
    fprintf (stderr, "Usage: %s barcode-list\n", argv[0]);
    return -1;
  }

  fp = fopen (argv[1], "r");
  if (fp == NULL) {
    return -2;
  }

  while ((read = getline (&line, &len, fp)) != -1) {
    int i;
    /* In the input, no barcode is >8 in length so this should suffice. */
    char pattern[16] = {0}; 
    unsigned int mask = 0;
    int unique_colours = 0;
    int num_wild = 0;
    int pattern_len;


    /* Count the number of unique colours */
    for (i = 0; i < read; i++) {
      switch (line[i]) {
        case 'r': mask |= PATTERN_R; break;
        case 'o': mask |= PATTERN_O; break;
        case 'y': mask |= PATTERN_Y; break;
        case 'g': mask |= PATTERN_G; break;
        case 'b': mask |= PATTERN_B; break;
        case 'v': mask |= PATTERN_V; break;
        case '?': num_wild++; break;
        case '\0': 
        case '\n':
        case '\r': read = i; /* Will force a break from the for loop*/ break;
        default: fprintf (stderr, "Unexpected character found: %c\n", line[i]);
      }
    }
    
    printf ("Considering number of instructions for line %.*s...\n",
      (int) read, line);

    while (mask > 0) {
      if (mask & 0x1) unique_colours++;
      mask >>= 1;
    }

    /*
     * If there's only one unique colour, it doesn't matter if it's repeating
     * or if there are wild - we only need a single instruction anyway so fast
     * exit the loop and go to the next
     */
    if (unique_colours == 1 || num_wild == read) {
      printf ("\t...only one unique colour found\n");
      num_instructions++;
      continue;
    }
    /* 
     * If we have as many unique colours as there are read then we already have
     * a complete barcode
     */
    if (unique_colours == read) {
      printf ("\t...unique colours matches length\n");
      num_instructions += read;
      continue;
    }

    /*
     * That exhausts the easy solutions to each row, now we have to actually
     * find a pattern that works. I can't think of a smarter solution so I'm
     * just going to brute force it character by character for wilds until it
     * works.
     */
    pattern_len = try_character (pattern, 0, line, read);
    if (pattern_len <= 0) {
      fprintf (stderr, "Failed to make a pattern to match barcode %s\n", line);
      num_instructions = -1;
      break;
    }
    printf ("\t...pattern %.*s of length %d matches barcode %.*s\n",
      pattern_len, pattern, pattern_len, (int) read, line);
    num_instructions += pattern_len;
  }

  if (num_instructions >= 0) {
    printf("Lowest number of instructions: %d\n", num_instructions);
  }

  fclose (fp);

  return (num_instructions >= 0)?0:-3;
}
