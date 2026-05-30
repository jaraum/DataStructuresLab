#include "sort.h"

#include <stdlib.h>

static void swap_entry(Entry *a, Entry *b) {
    Entry temp = *a;
    *a = *b;
    *b = temp;
}

void select_sort(List *list) {
    for (int i = 0; i < list->n - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < list->n; ++j) {
            if (list->D[j].key < list->D[min_index].key) {
                min_index = j;
            }
        }
        if (min_index != i) {
            swap_entry(&list->D[i], &list->D[min_index]);
        }
    }
}

void insert_sort(List *list) {
    for (int i = 1; i < list->n; ++i) {
        Entry temp = list->D[i];
        int j = i - 1;
        while (j >= 0 && list->D[j].key > temp.key) {
            list->D[j + 1] = list->D[j];
            --j;
        }
        list->D[j + 1] = temp;
    }
}

void bubble_sort(List *list) {
    for (int i = 0; i < list->n - 1; ++i) {
        int swapped = 0;
        for (int j = 0; j < list->n - 1 - i; ++j) {
            if (list->D[j].key > list->D[j + 1].key) {
                swap_entry(&list->D[j], &list->D[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

static int median_of_three(List *list, int left, int right) {
    int mid = left + (right - left) / 2;

    if (list->D[mid].key < list->D[left].key) {
        swap_entry(&list->D[left], &list->D[mid]);
    }
    if (list->D[right].key < list->D[left].key) {
        swap_entry(&list->D[left], &list->D[right]);
    }
    if (list->D[right].key < list->D[mid].key) {
        swap_entry(&list->D[mid], &list->D[right]);
    }

    swap_entry(&list->D[mid], &list->D[right - 1]);
    return list->D[right - 1].key;
}

static void quick_sort_range(List *list, int left, int right) {
    if (left >= right) {
        return;
    }

    if (right - left < 16) {
        for (int i = left + 1; i <= right; ++i) {
            Entry temp = list->D[i];
            int j = i - 1;
            while (j >= left && list->D[j].key > temp.key) {
                list->D[j + 1] = list->D[j];
                --j;
            }
            list->D[j + 1] = temp;
        }
        return;
    }

    KeyType pivot = median_of_three(list, left, right);
    int i = left;
    int j = right - 1;

    for (;;) {
        while (list->D[++i].key < pivot) {
        }
        while (list->D[--j].key > pivot) {
        }
        if (i < j) {
            swap_entry(&list->D[i], &list->D[j]);
        } else {
            break;
        }
    }

    swap_entry(&list->D[i], &list->D[right - 1]);
    quick_sort_range(list, left, i - 1);
    quick_sort_range(list, i + 1, right);
}

void quick_sort(List *list) {
    quick_sort_range(list, 0, list->n - 1);
}

static void merge(List *list, Entry temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (list->D[i].key <= list->D[j].key) {
            temp[k++] = list->D[i++];
        } else {
            temp[k++] = list->D[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = list->D[i++];
    }
    while (j <= right) {
        temp[k++] = list->D[j++];
    }

    for (i = left; i <= right; ++i) {
        list->D[i] = temp[i];
    }
}

static void merge_sort_range(List *list, Entry temp[], int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    merge_sort_range(list, temp, left, mid);
    merge_sort_range(list, temp, mid + 1, right);
    merge(list, temp, left, mid, right);
}

void merge_sort(List *list) {
    Entry *temp = (Entry *)malloc(sizeof(Entry) * (size_t)list->n);
    if (temp == NULL) {
        return;
    }

    merge_sort_range(list, temp, 0, list->n - 1);
    free(temp);
}

static void sift_down(List *list, int start, int end) {
    int parent = start;

    while (parent * 2 + 1 <= end) {
        int child = parent * 2 + 1;
        int swap_index = parent;

        if (list->D[swap_index].key < list->D[child].key) {
            swap_index = child;
        }
        if (child + 1 <= end && list->D[swap_index].key < list->D[child + 1].key) {
            swap_index = child + 1;
        }
        if (swap_index == parent) {
            return;
        }

        swap_entry(&list->D[parent], &list->D[swap_index]);
        parent = swap_index;
    }
}

void heap_sort(List *list) {
    for (int start = (list->n - 2) / 2; start >= 0; --start) {
        sift_down(list, start, list->n - 1);
    }

    for (int end = list->n - 1; end > 0; --end) {
        swap_entry(&list->D[0], &list->D[end]);
        sift_down(list, 0, end - 1);
    }
}
