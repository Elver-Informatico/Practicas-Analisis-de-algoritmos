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
#include "times.h"
#include "sorting.h"
#include "permutations.h"

/***************************************************/
/* Function: average_sorting_time Date:            */
/*                                                 */
/* Your documentation                              */
/***************************************************/
short average_sorting_time(pfunc_sort metodo, int n_perms, int N, PTIME_AA ptime)
{
  double seconds;
  int **perm = NULL;
  int i, ob;
  long total_ob = 0;
  int min_ob = 0, max_ob = 0;
  clock_t start, end;

  if (!metodo || !ptime || n_perms <= 0 || N <= 0)
    return ERR;


  perm = generate_permutations(n_perms, N);
  if (perm == NULL)
    return ERR;


  start = clock();
  if (start == (clock_t)-1) {
    free_permutations(perm, n_perms);
    return ERR;
  }


  for (i = 0; i < n_perms; i++)
  {
    ob = metodo(perm[i], 0, N - 1);
    if (ob == ERR) {
      free_permutations(perm, n_perms);
      return ERR;
    }

    total_ob += ob;

    if (i == 0 || ob < min_ob) min_ob = ob;
    if (i == 0 || ob > max_ob) max_ob = ob;
  }

  end = clock();


  free_permutations(perm, n_perms);


  seconds = (end - start) / CLOCKS_PER_SEC;
  seconds /= n_perms;

  
  ptime->n_elems = n_perms;
  ptime->time = seconds;
  ptime->average_ob = total_ob / n_perms;
  ptime->min_ob = min_ob;
  ptime->max_ob = max_ob;

  return OK;
}
/***************************************************/
/* Function: generate_sorting_times Date:          */
/*                                                 */
/* Your documentation                              */
/***************************************************/
short generate_sorting_times(pfunc_sort method, char *file, int num_min, int num_max, int incr, int n_perms)
{
  int j = 0, n_times, N;
  PTIME_AA ptime;

  if (!method || !file || num_min < 1 || num_max < num_min || incr <= 0 || n_perms <= 0)
  {
    return ERR;
  }

  n_times = ((num_max - num_min) / incr) + 1;

  ptime = calloc(n_times, sizeof(TIME_AA));
  if (!ptime)
  {
    return ERR;
  }

  for ( N = num_min; N <= num_max; N += incr)
  {
    if (average_sorting_time(method, n_perms, N, &ptime[j]) == ERR)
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

  for ( i = 0; i < n_times; i++)
  {
    fprintf(f, "N:%d | N_elems:%d | Time:%.6f | Average:%.3f | Min:%d | Max:%d\n",
      ptime[i].n_elems, ptime[i].time, ptime[i].average_ob, ptime[i].min_ob, ptime[i].max_ob);
  }

  fclose(f);

  return OK;
}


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


/*A modo de ayuda, la funci´on average search time debe realizar los siguientes pasos:
1. Generar n perms permutaciones de size claves mediante generate permutations. Cada permutaci´on contiene
las claves de 1 a size.
2. Reservar espacio para n perms diccionarios y crear cada uno con capacidad size y el orden indicado por order.
3. Insertar en cada diccionario la permutaci´on correspondiente mediante massive insertion dictionary.
4. Reservar espacio para n keys claves de b´usqueda y generarlas mediante generator. La misma secuencia de
claves se usar´a para buscar en todos los diccionarios.
5. Iniciar el cron´ometro y, para cada diccionario, buscar las n keys claves generadas. Si una b´usqueda devuelve
ERR o no encuentra la clave, la funci´on devolver´a ERR.
6. Acumular el total de operaciones b´asicas y registrar los valores m´ınimo y m´aximo observados.
7. Detener el cron´ometro y rellenar ptime con el tama˜no del diccionario, el total de n perms*n keys b´usquedas, el
tiempo medio por b´usqueda y las estad´ısticas de operaciones b´asicas.
8. Liberar las permutaciones, los diccionarios y la tabla de claves de b´usqueda.*/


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

  perms = generate_permutations(n_perms, size);
  if (perms == NULL) return ERR;

  dict = (PDICT *)malloc(n_perms * sizeof(PDICT));
  if (dict == NULL) return ERR;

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
    free(perms[i]);
    free_dictionary(dict[i]);
  }
  free(perms);
  free(dict);
  free(keys);

  return OK;
}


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