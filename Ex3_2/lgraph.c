//
// Created by wangjiacheng on 2026/5/21.
//

#include "lgraph.h"
#include <stdlib.h>

Status Init(LGraph *lg, int nSize) {
  lg->n = nSize;
  lg->e = 0;
  lg->a = (ENode **)malloc(nSize * sizeof(ENode *));
  if (!lg->a) {
    return ERROR;
  } else {
    for (int i = 0; i < lg->n; i++)
      lg->a[i] = NULL;
    return OK;
  }
}

void Destroy(LGraph *lg) {
  ENode *p, *q;
  for (int i = 0; i < lg->n; i++) {
    p = lg->a[i];
    q = p;
    while (p) {
      p = p->nextArc;
      free(q);
      q = p;
    }
  }
  free(lg->a);
}

Status Exist(LGraph *lg, int u, int v) {
  ENode *p;
  if (u < 0 || v < 0 || u > lg->n - 1 || v > lg->n - 1 || u == v)
    return ERROR;
  p = lg->a[u];
  while (p && p->adjVex != v)
    p = p->nextArc;
  if (!p)
    return ERROR;
  else
    return OK;
}

Status Insert(LGraph *lg, int u, int v, ElemType w) {
  ENode *p;
  if (u < 0 || v < 0 || u > lg->n - 1 || v > lg->n - 1 || u == v)
    return ERROR;
  if (Exist(lg, u, v) == OK)
    return ERROR;
  p = (ENode *)malloc(sizeof(ENode));
  p->adjVex = v;
  p->w = w;
  p->nextArc = lg->a[u];
  lg->a[u] = p;
  lg->e++;
  return OK;
}

Status Remove(LGraph *lg, int u, int v) {
  ENode *p, *q;
  if (u < 0 || v < 0 || u > lg->n - 1 || v > lg->n - 1 || u == v)
    return ERROR;
  p = lg->a[u], q = NULL;
  while (p && p->adjVex != v) {
    q=p;
    p=p->nextArc;
  }
  if (!p)
    return ERROR;
  if (q)
    q->nextArc = p->nextArc;
  else
    lg->a[u] = p->nextArc;
  free(p);
  lg->e--;
  return OK;
}
