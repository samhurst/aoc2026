#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <glib.h>

void free_func (gpointer data)
{
  free (data);
}

typedef enum {
  MODE_MOST,
  MODE_LEAST,
  MODE_MAX
} FindMode;

int main (int argc, char *argv[])
{
  int rv = 0;
  FILE *fp;
  char *line;
  size_t len = 0;
  ssize_t read= 0;
  GHashTable *ids;
  GHashTableIter ids_iter;
  gpointer ids_iter_key, ids_iter_value;
  int most_common[3] = {-1, -1, -1};
  FindMode mode;

  if (argc != 3) return -1;

  if (strncasecmp (argv[2], "most", 4) == 0) {
    mode = MODE_MOST;
  } else if (strncasecmp (argv[2], "least", 5) == 0) {
    mode = MODE_LEAST;
  } else {
    return -2;
  }

  fp = fopen (argv[1], "r");
  if (fp == NULL) return -2;

  /* Read in the list of numbers and insert them into the hash table */
  ids = g_hash_table_new_full (g_int_hash, g_int_equal, free_func, free_func);
  if (ids == NULL) {
    rv = -3;
    goto close_file;
  }

  while ((read = getline (&line, &len, fp)) != -1) {
    int id;
    gpointer hash_value;
    /*fprintf (stderr, "Read input line length %ld: %s\n", read, line);*/
    id = (int) strtol (line, NULL, 10);
    /*fprintf (stderr, "\tInt: %d\n", id);*/
    
    hash_value = g_hash_table_lookup (ids, (gconstpointer) &id);
    if (hash_value) {
      (*((int *) hash_value))++;
    } else {
      gpointer id_value = (gpointer) malloc (sizeof (int));
      if (id_value == NULL) {
        rv = -4;
        goto delete_hashtable;
      }
      *((int *) id_value) = id;
      hash_value = (gpointer) malloc (sizeof (int));
      if (hash_value == NULL) {
        free (id_value);
        rv = -5;
        goto delete_hashtable;
      }
      *((int *) hash_value) = 1;
      g_hash_table_insert (ids, id_value, hash_value);
    }
  }

  /* Iterate through the list, find the three most common (in order) */
  g_hash_table_iter_init (&ids_iter, ids);
  while (g_hash_table_iter_next (&ids_iter, &ids_iter_key, &ids_iter_value))
  {
    gpointer id_value;
    int i;

    /*fprintf (stderr, "Testing ID %d with value %d...\n",
      *(int *) ids_iter_key, *(int *) ids_iter_value);*/
    
    for (i = 0; i < 3; i++) {
      if (most_common[i] == -1) {
        most_common[i] = *(int *) ids_iter_key;
        break;
      } else {
        id_value = g_hash_table_lookup (ids, (gconstpointer) &most_common[i]);
        if (id_value == NULL) {
          fprintf (stderr, "ERROR: Couldn't find ID %d in hash table!\n", most_common[i]);
          rv = -6;
          goto delete_hashtable;
        }
  
        if (((mode == MODE_MOST) && (*((int *) ids_iter_value) > *((int *) id_value))) ||
            ((mode == MODE_LEAST) && (*((int *) ids_iter_value) < *((int *) id_value)))) {
          switch (i) {
            case 0: most_common[i+2] = most_common[i+1];
            case 1: most_common[i+1] = most_common[i];
            case 2: most_common[i] = *(int *) ids_iter_key; break;
            default: break;
          }
          break;
        }
      }
    }
  }

  printf("The three %s common values, in order, are [%d] [%d] [%d]\n",
    (mode == MODE_MOST)?("most"):("least"), most_common[0], most_common[1],
    most_common[2]);

  /* Multiply the three together and print the result */
  printf("%d\n", most_common[0] * most_common[1] * most_common[2]);

delete_hashtable:
  g_hash_table_destroy (ids);

close_file:
  fclose (fp);
  return rv;
}
