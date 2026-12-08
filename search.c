#include <stdio.h>
#include <stdlib.h>

#include "search.h"

PDICT init_dictionary(int size, char order) {
    PDICT d = NULL;

    if (size <= 0 || (order != SORTED && order != NOT_SORTED)) {
        return NULL;
    }

    d = (PDICT)calloc(1, sizeof(DICT));
    if (!d) {
        return NULL;
    }

    d->table = (int *)calloc(size, sizeof(int));
    if (!d->table) {
        free(d);
        return NULL;
    }

    d->size = size;
    d->n_data = 0;
    d->order = order;

    return d;
}

void free_dictionary(PDICT pdict) {
    if (pdict) {
        if (pdict->table) {
            free(pdict->table);
        }
        free(pdict);
    }
}

int insert_dictionary(PDICT pdict, int key) {
    int j, OB = 0;

    if (!pdict || !pdict->table || pdict->n_data >= pdict->size) {
        return ERR;
    }

    if (pdict->order == NOT_SORTED) {
        pdict->table[pdict->n_data] = key;
        pdict->n_data++;
        return 1;
    } else {
        j = pdict->n_data - 1;
        while (j >= 0 && pdict->table[j] > key) {
            OB++;
            pdict->table[j + 1] = pdict->table[j];
            j--;
        }
        pdict->table[j + 1] = key;
        pdict->n_data++;
        return OB;
    }
}

int massive_insertion_dictionary(PDICT pdict, int *keys, int n_keys) {
    int i, res, OB = 0;

    if (!pdict || !keys || n_keys <= 0) {
        return ERR;
    }

    for (i = 0; i < n_keys; i++) {
        res = insert_dictionary(pdict, keys[i]);
        if (res == ERR) {
            return ERR;
        }
        OB += res;
    }

    return OB;
}

int search_dictionary(PDICT pdict, int key, int *ppos, pfunc_search method) {
    int OB = 0;

    if (!pdict || !pdict->table || !ppos || !method) {
        return ERR;
    }

    if (pdict->n_data == 0) {
        *ppos = NOT_FOUND;
        return 0;
    }

    OB = method(pdict->table, 0, pdict->n_data - 1, key, ppos);

    if (OB == ERR) {
        return ERR;
    }

    return OB;
}

int bin_search(int *table, int F, int L, int key, int *ppos) {
    int M, OB = 0;

    if (!table || !ppos) {
        return ERR;
    }

    if (F > L) {
        *ppos = NOT_FOUND;
        return 0;
    }

    M = (F + L) / 2;

    if (table[M] == key) {
        *ppos = M;
        return 1;
    }

    if (key < table[M]) {
        OB = bin_search(table, F, M - 1, key, ppos);
    } else {
        OB = bin_search(table, M + 1, L, key, ppos);
    }

    if (OB == ERR) {
        return ERR;
    }

    return 1 + OB;
}

int lin_search(int *table, int F, int L, int key, int *ppos) {
    int i, OB = 0;

    if (F > L || !table || !ppos) {
        return ERR;
    }

    for (i = F; i <= L; i++) {
        OB++;
        if (table[i] == key) {
            *ppos = i;
            return OB;
        }
    }

    *ppos = NOT_FOUND;
    return OB;
}

int lin_auto_search(int *table, int F, int L, int key, int *ppos){
    int i, temp, OB = 0;

    if (F > L || !table || !ppos) {
        return ERR;
    }

    for (i = F; i <= L; i++) {
        OB++;
        if (table[i] == key) {
            if (i > F) {
                temp = table[i];
                table[i] = table[i - 1];
                table[i - 1] = temp;
                *ppos = i - 1;
            } else {
                *ppos = i;
            }
            return OB;
        }
    }

    *ppos = NOT_FOUND;
    return OB;
}