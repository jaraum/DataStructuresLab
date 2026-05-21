//
// Created by wangjiacheng on 2026/5/21.
//

#include "mgraph.h"
#include <stdlib.h>


Status Init(MGraph *mg, int nSize, ElemType noEdgeValue) {
  mg->n = nSize;
  mg->noEdge = noEdgeValue;
  mg->e = 0;
  mg->a = (ElemType **) malloc(nSize * sizeof(ElemType));

  if (!mg->a)
    return ERROR;
  for (int i = 0; i < mg->n; i++) {
    mg->a[i] = (ElemType *) malloc(nSize * sizeof(ElemType));
    for (int j = 0; j < mg->n; j++) {
      mg->a[i][j] = 0;
    }
  }
  return OK;
}

void Destroy(MGraph *mg) {
  for (int i = 0; i < mg->n; i++) {
    free(mg->a[i]);
  }
  free(mg->a);
}

/// 边的搜索
Status Exist(MGraph *mg, int u, int v) {
  if (u < 0 || v < 0 || u > mg->n - 1 || v > mg->n - 1 || u == v || mg->a[u][v] == mg->noEdge)
    return ERROR;
  return OK;
}

Status Insert(MGraph *mg, int u, int v, ElemType w) {
  if (u < 0 || v < 0 || u > mg->n - 1 || v > mg->n - 1 || u == v)
    return ERROR;
  if (mg->a[u][v] != mg->noEdge)
    return ERROR;
  mg->a[u][v] = w;
  mg->e++;
  return OK;
}

Status Remove(MGraph *mg, int u, int v) {
  if (u < 0 || v < 0 || u > mg->n - 1 || v > mg->n - 1 || u == v)
    return ERROR;
  if (mg->a[u][v] == mg->noEdge)
    return ERROR;
  mg->a[u][v] = mg->noEdge;
  mg->e--;
  return OK;
}
