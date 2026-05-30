#ifndef EX4_LIST_H
#define EX4_LIST_H

#define MaxSize 100000

typedef int KeyType;
typedef int DataType;

typedef struct entry {
    KeyType key;
    DataType data;
} Entry;

typedef struct list {
    int n;
    Entry D[MaxSize];
} List;

#endif
