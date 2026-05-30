//
// Created by wangjiacheng on 2026/5/21.
//
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "mgraph.h"
#include "queue.h"

void DFS_Recursive(MGraph *mg, int v, bool *visited);
Status BFS(MGraph *mg, int start);
Status DFS(MGraph *mg, int start);

int main() {

  // ============ 默认demo图（已注释） ============

  // 创建图，5个顶点
  MGraph mg;
  Init(&mg, 5, 0);

  // 插入边（有向图）
  // 0 -> 1, 0 -> 2
  Insert(&mg, 0, 1, 1);
  Insert(&mg, 0, 2, 1);
  // 1 -> 3
  Insert(&mg, 1, 3, 1);
  // 2 -> 4
  Insert(&mg, 2, 4, 1);
  // 3 -> 4
  Insert(&mg, 3, 4, 1);

  // 从顶点0开始进行BFS遍历
  BFS(&mg, 0);

  // 从顶点0开始进行DFS遍历
  DFS(&mg, 0);

  // 销毁图
  Destroy(&mg);

  // ===============================================

  // // ============ 手动创建图 ============
  // MGraph mg;
  // int vertexCount, edgeCount, start;
  //
  // // 输入顶点数
  // printf("Please input the number of vertices: ");
  // scanf("%d", &vertexCount);
  //
  // // 初始化图
  // Init(&mg, vertexCount, 0);
  //
  // // 输入边数
  // printf("Please input the number of edges: ");
  // scanf("%d", &edgeCount);
  //
  // // 手动添加边
  // printf("Please input %d edges (format: from to weight):\n", edgeCount);
  // for (int i = 0; i < edgeCount; i++) {
  //   int u, v, w;
  //   printf("Edge %d: ", i + 1);
  //   scanf("%d %d %d", &u, &v, &w);
  //
  //   if (Insert(&mg, u, v, w) == ERROR) {
  //     printf("  Insert failed! Invalid vertex numbers or edge already exists.\n");
  //     i--; // 重新输入这条边
  //   } else {
  //     printf("  Insert success.\n");
  //   }
  // }
  //
  // // 输入遍历起点
  // printf("\nPlease input the start vertex for BFS: ");
  // scanf("%d", &start);
  // BFS(&mg, start);
  //
  // printf("Please input the start vertex for DFS: ");
  // scanf("%d", &start);
  // DFS(&mg, start);
  //
  // // 销毁图
  // Destroy(&mg);
  // // =====================================

  return 0;
}


// 递归DFS辅助函数
void DFS_Recursive(MGraph *mg, int v, bool *visited) {
  visited[v] = true;
  printf("%d", v);

  // 访问所有邻接顶点
  for (int i = 0; i < mg->n; i++) {
    if (mg->a[v][i] != mg->noEdge && !visited[i]) {
      printf(",");
      DFS_Recursive(mg, i, visited);
    }
  }
}

// BFS遍历
Status BFS(MGraph *mg, int start) {
  if (start < 0 || start >= mg->n)
    return ERROR;

  bool *visited = (bool *) malloc(sizeof(bool) * mg->n);
  for (int i = 0; i < mg->n; i++) {
    visited[i] = false;
  }

  Queue *q = InitQueue(mg->n);

  visited[start] = true;
  Enqueue(q, start);

  printf("BFS: %d", start);

  while (!IsEmpty(q)) {
    int v = Dequeue(q);

    // 访问v的所有邻接顶点
    for (int i = 0; i < mg->n; i++) {
      if (mg->a[v][i] != mg->noEdge && !visited[i]) {
        visited[i] = true;
        Enqueue(q, i);
        printf(",%d", i);
      }
    }
  }

  printf("\n");

  DestroyQueue(q);
  free(visited);

  return OK;
}

// DFS遍历
Status DFS(MGraph *mg, int start) {
  if (start < 0 || start >= mg->n)
    return ERROR;

  bool *visited = (bool *) malloc(sizeof(bool) * mg->n);
  for (int i = 0; i < mg->n; i++) {
    visited[i] = false;
  }

  printf("DFS: ");
  DFS_Recursive(mg, start, visited);
  printf("\n");

  free(visited);

  return OK;
}
