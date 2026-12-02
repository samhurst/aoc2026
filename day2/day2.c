#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SEQUENCE_LEN 6

#define COUNT_R 0
#define COUNT_O 1
#define COUNT_Y 2
#define COUNT_G 3
#define COUNT_B 4
#define COUNT_V 5

size_t write_n_chars (char *buf, char c, size_t num)
{
  size_t i;
  for (i = 0; i < num; i++) {
    buf[i] = c;
  }
  return num;
}

int main (int argc, char *argv[])
{
  static char sequence[] = "roygbv";
  size_t len;
  char *new_sequence;
  size_t counts[6] = {0, 0, 0, 0, 0, 0};
  size_t input_i = 0, seq_i = 0;

  if (argc != 2) {
    fprintf (stderr, "Usage: %s program-string\n", argv[0]);
    return -1;
  }

  len = strlen(argv[1]);
  new_sequence = (char *) malloc (sizeof (char) * (len + 1));
  if (new_sequence == NULL) {
    fprintf (stderr, "Malloc failed\n");
    return -2;
  }

  for (input_i = 0; input_i < len; input_i++)
  {
    switch (argv[1][input_i]) {
      case 'r': counts[COUNT_R]++; break;
      case 'o': counts[COUNT_O]++; break;
      case 'y': counts[COUNT_Y]++; break;
      case 'g': counts[COUNT_G]++; break;
      case 'b': counts[COUNT_B]++; break;
      case 'v': counts[COUNT_V]++; break;
      default:
        fprintf(stderr, "INPUT STRING ERROR: Unknown character %c\n",
          argv[1][input_i]);
    }
  }

  input_i = write_n_chars (new_sequence, 'r', counts[COUNT_R]);
  input_i += write_n_chars (new_sequence + input_i, 'v', counts[COUNT_V]);
  input_i += write_n_chars (new_sequence + input_i, 'b', counts[COUNT_B]);
  input_i += write_n_chars (new_sequence + input_i, 'g', counts[COUNT_G]);
  input_i += write_n_chars (new_sequence + input_i, 'y', counts[COUNT_Y]);
  input_i += write_n_chars (new_sequence + input_i, 'o', counts[COUNT_O]);

  printf ("Counts: R:%lu O:%lu Y:%lu G:%lu B:%lu V:%lu - total length %lu\n",
    counts[COUNT_R], counts[COUNT_O], counts[COUNT_Y], counts[COUNT_G],
    counts[COUNT_B], counts[COUNT_V], input_i);

  printf ("New sequence: %s\n", new_sequence);

  for (input_i = 0; input_i < len; input_i++)
  {
    seq_i++;
    while (new_sequence[input_i] != sequence[seq_i % SEQUENCE_LEN]) {
      seq_i++;
    }
  }

  printf ("Total distance travelled: %lu\n", seq_i);

  free (new_sequence);

  return 0;
}
