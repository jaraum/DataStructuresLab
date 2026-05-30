#include "data_gen.h"

#include <stdlib.h>

void generate_random_list(List *list, int n) {
    if (n < 0) {
        n = 0;
    }
    if (n > MaxSize) {
        n = MaxSize;
    }

    list->n = n;
    for (int i = 0; i < n; ++i) {
        list->D[i].key = rand();
        list->D[i].data = list->D[i].key;
    }
}

void copy_list(const List *source, List *target) {
    target->n = source->n;
    for (int i = 0; i < source->n; ++i) {
        target->D[i] = source->D[i];
    }
}

int is_sorted(const List *list) {
    for (int i = 1; i < list->n; ++i) {
        if (list->D[i - 1].key > list->D[i].key) {
            return 0;
        }
    }
    return 1;
}
