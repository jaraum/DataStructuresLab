#ifndef EX4_DATA_GEN_H
#define EX4_DATA_GEN_H

#include "list.h"

void generate_random_list(List *list, int n);
void copy_list(const List *source, List *target);
int is_sorted(const List *list);

#endif
