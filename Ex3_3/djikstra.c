//
// Created by wangjiacheng on 2026/5/21.
//

#include "djikstra.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define INF (INT_MAX / 2)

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

static void PrintPath(int *pre, int v) {
  if (pre[v] != -1) {
    PrintPath(pre, pre[v]);
    printf(" -> ");
  }
  printf("%d", v);
}

void Dijkstra(LGraph *lg, int source, int target) {
  int *dist = (int *)malloc(lg->n * sizeof(int));
  int *visited = (int *)malloc(lg->n * sizeof(int));
  int *pre = (int *)malloc(lg->n * sizeof(int));

  if (!dist || !visited || !pre || source < 0 || source >= lg->n ||
      target < 0 || target >= lg->n) {
    printf("Dijkstra failed: invalid vertex or insufficient memory.\n");
    free(dist);
    free(visited);
    free(pre);
    return;
  }

  for (int i = 0; i < lg->n; i++) {
    dist[i] = INF;
    visited[i] = 0;
    pre[i] = -1;
  }
  dist[source] = 0;

  for (int i = 0; i < lg->n; i++) {
    int u = -1;
    int minDist = INF;

    for (int j = 0; j < lg->n; j++) {
      if (!visited[j] && dist[j] < minDist) {
        u = j;
        minDist = dist[j];
      }
    }

    if (u == -1)
      break;

    visited[u] = 1;
    if (u == target)
      break;

    for (ENode *p = lg->a[u]; p; p = p->nextArc) {
      int v = p->adjVex;
      if (!visited[v] && dist[u] + p->w < dist[v]) {
        dist[v] = dist[u] + p->w;
        pre[v] = u;
      }
    }
  }

  printf("Shortest path from %d to %d: ", source, target);
  if (dist[target] == INF) {
    printf("unreachable\n");
  } else {
    printf("cost = %d, path = ", dist[target]);
    PrintPath(pre, target);
    printf("\n");
  }

  free(dist);
  free(visited);
  free(pre);
}
