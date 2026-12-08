#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "search.h"
#include "times.h"
#include "gen.h"

int main(void) {
    int min_size = 1000, max_size = 10000, incr = 1000;
    int n_perms = 100, n_keys = 10000;
    srand(time(NULL));

    printf("Ejecutando experimentos Uniforme...\n");
    generate_search_times(lin_search,      SORTED,     "unif_ord_lin.dat",   min_size, max_size, incr, n_perms, uniform_key_generator, n_keys);
    generate_search_times(bin_search,      SORTED,     "unif_ord_bin.dat",   min_size, max_size, incr, n_perms, uniform_key_generator, n_keys);
    generate_search_times(lin_auto_search, SORTED,     "unif_ord_auto.dat",  min_size, max_size, incr, n_perms, uniform_key_generator, n_keys);
    generate_search_times(lin_search,      NOT_SORTED, "unif_des_lin.dat",   min_size, max_size, incr, n_perms, uniform_key_generator, n_keys);
    generate_search_times(lin_auto_search, NOT_SORTED, "unif_des_auto.dat",  min_size, max_size, incr, n_perms, uniform_key_generator, n_keys);

    printf("Ejecutando experimentos Potencial...\n");
    generate_search_times(lin_search,      SORTED,     "pot_ord_lin.dat",    min_size, max_size, incr, n_perms, potential_key_generator, n_keys);
    generate_search_times(bin_search,      SORTED,     "pot_ord_bin.dat",    min_size, max_size, incr, n_perms, potential_key_generator, n_keys);
    generate_search_times(lin_auto_search, SORTED,     "pot_ord_auto.dat",   min_size, max_size, incr, n_perms, potential_key_generator, n_keys);
    generate_search_times(lin_search,      NOT_SORTED, "pot_des_lin.dat",    min_size, max_size, incr, n_perms, potential_key_generator, n_keys);
    generate_search_times(lin_auto_search, NOT_SORTED, "pot_des_auto.dat",   min_size, max_size, incr, n_perms, potential_key_generator, n_keys);

    printf("Ejecutando experimentos Gaussiano...\n");
    generate_search_times(lin_search,      SORTED,     "gauss_ord_lin.dat",  min_size, max_size, incr, n_perms, gaussian_key_generator, n_keys);
    generate_search_times(bin_search,      SORTED,     "gauss_ord_bin.dat",  min_size, max_size, incr, n_perms, gaussian_key_generator, n_keys);
    generate_search_times(lin_auto_search, SORTED,     "gauss_ord_auto.dat", min_size, max_size, incr, n_perms, gaussian_key_generator, n_keys);
    generate_search_times(lin_search,      NOT_SORTED, "gauss_des_lin.dat",  min_size, max_size, incr, n_perms, gaussian_key_generator, n_keys);
    generate_search_times(lin_auto_search, NOT_SORTED, "gauss_des_auto.dat", min_size, max_size, incr, n_perms, gaussian_key_generator, n_keys);

    printf("Datos generados correctamente.\n");
    return 0;
}