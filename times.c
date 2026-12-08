/**
 *
 * Descripcion: Implementation of time measurement functions
 *
 * Fichero: times.c
 * Autor: Carlos Aguirre Maeso
 * Version: 1.0
 * Fecha: 16-09-2019
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <limits.h>
#include "times.h"
#include "search.h"
#include "permutations.h"

void free_permutations(int **perm, int n_perms)
{
  int i;
  if (perm == NULL) return;

  for (i = 0; i < n_perms; i++) {
    if (perm[i] != NULL) {
      free(perm[i]);
    }
  }
  free(perm);
}

/***************************************************/
/* Function: save_time_table Date:                 */
/*                                                 */
/* Your documentation                              */
/***************************************************/
short save_time_table(char *file, PTIME_AA ptime, int n_times)
{
  FILE *f = NULL;
  int i;
  if (!file || !ptime || n_times <= 0)
    return ERR;

  f = fopen(file, "w");
  if (!f)
    return ERR;

  for (i = 0; i < n_times; i++)
  {
    fprintf(f, "N:%d | N_elems:%d | Time:%.9f | Average:%.3f | Min:%d | Max:%d\n",
      ptime[i].size, ptime[i].n_elems, ptime[i].time, ptime[i].average_ob, ptime[i].min_ob, ptime[i].max_ob);
  }

  fclose(f);
  return OK;
}

/***************************************************/
/* Function: average_search_time Date:             */
/*                                                 */
/* Your documentation                              */
/***************************************************/
short average_search_time(pfunc_search method, char order, int size, int n_perms,
    pfunc_key_generator generator, int n_keys, PTIME_AA ptime)
{
  int **perms;
  int i, j;
  PDICT *dict;
  int *keys;
  int res;
  int index;
  clock_t start, fin;
  long operaciones = 0;
  int min_ob = INT_MAX;
  int max_ob = 0;

  if (!method || !generator || !ptime || size <= 0 || n_perms <= 0 || n_keys <= 0)
    return ERR;

  perms = generate_permutations(n_perms, size);
  if (perms == NULL) return ERR;

  dict = (PDICT *)malloc(n_perms * sizeof(PDICT));
  if (dict == NULL) {
    free_permutations(perms, n_perms);
    return ERR;
  }

  for (i = 0; i < n_perms; i++)
  {
    dict[i] = init_dictionary(size, order);
    if (dict[i] == NULL) return ERR;
    massive_insertion_dictionary(dict[i], perms[i], size);
  }

  keys = (int *)malloc(n_keys * sizeof(int));
  if (keys == NULL) return ERR;
  generator(keys, n_keys, size);

  /* inicializar el cronometro */
  start = clock();

  /* buscar las claves de busqueda */
  for (i = 0; i < n_perms; i++)
  {
    for (j = 0; j < n_keys; j++)
    {
      res = search_dictionary(dict[i], keys[j], &index, method);
      if (res == ERR || index == NOT_FOUND) return ERR;

      operaciones += res;
      if (res < min_ob)
      {
        min_ob = res;
      } 
      if (res > max_ob)
      {
        max_ob = res;
      } 
    }
  }

  fin = clock();

  ptime->size = size;
  ptime->n_elems = n_perms * n_keys;
  ptime->time = ((double)(fin - start) / CLOCKS_PER_SEC) / (n_perms * n_keys);
  ptime->average_ob = (double)operaciones / (n_perms * n_keys);
  ptime->min_ob = min_ob;
  ptime->max_ob = max_ob;

  for (i = 0; i < n_perms; i++)
  {
    free_dictionary(dict[i]);
  }
  free_permutations(perms, n_perms);
  free(dict);
  free(keys);

  return OK;
}

/***************************************************/
/* Function: generate_search_times Date:           */
/*                                                 */
/* Your documentation                              */
/***************************************************/
short generate_search_times(pfunc_search method, char order, char *file, int min_size, int max_size, int size_incr, int n_perms, pfunc_key_generator generator, int n_keys)
{
  int j = 0, n_times, size;
  PTIME_AA ptime;

  if (!method || !file || min_size < 1 || max_size < min_size || size_incr <= 0 || n_perms <= 0 || !generator || n_keys <= 0)
    return ERR;

  n_times = ((max_size - min_size) / size_incr) + 1;

  ptime = (PTIME_AA)calloc(n_times, sizeof(TIME_AA));
  if (!ptime)
    return ERR;

  for (size = min_size; size <= max_size; size += size_incr)
  {
    if (average_search_time(method, order, size, n_perms, generator, n_keys, &ptime[j]) == ERR)
    {
      free(ptime);
      return ERR;
    }
    j++;
  }

  if (save_time_table(file, ptime, n_times) == ERR)
  {
    free(ptime);
    return ERR;
  }

  free(ptime);
  return OK;
}