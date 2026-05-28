//
// Created by wangjiacheng on 2026/5/28.
//
#include <stdio.h>
#include "djikstra.h"

int main () {
  LGraph graph;
  int n, e, source, target;

  printf("Input n e: ");
  if (scanf("%d%d", &n, &e) != 2 || n <= 0 || e < 0) {
    printf("Invalid graph size.\n");
    return 1;
  }

  if (Init(&graph, n) == ERROR) {
    printf("Failed to initialize graph.\n");
    return 1;
  }

  printf("Input each edge: start end cost\n");
  for (int i = 0; i < e; i++) {
    int u, v, w;
    if (scanf("%d%d%d", &u, &v, &w) != 3) {
      printf("Invalid edge input.\n");
      Destroy(&graph);
      return 1;
    }
    if (w < 0) {
      printf("Dijkstra requires non-negative edge cost.\n");
      Destroy(&graph);
      return 1;
    }
    if (Insert(&graph, u, v, w) == ERROR) {
      printf("Invalid or duplicate edge: %d -> %d.\n", u, v);
      Destroy(&graph);
      return 1;
    }
  }

  printf("Input source and target: ");
  if (scanf("%d%d", &source, &target) != 2) {
    printf("Invalid source or target.\n");
    Destroy(&graph);
    return 1;
  }

  Dijkstra(&graph, source, target);
  Destroy(&graph);
  return 0;
}
