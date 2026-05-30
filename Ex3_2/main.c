//
// Created by wangjiacheng on 2026/5/21.
//

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "lgraph.h"
#include "queue.h"

void DFS_Recursive(LGraph *lg, int v, bool *visited);
Status BFS(LGraph *lg, int start);
Status DFS(LGraph *lg, int start);

int main() {

  // ============ 默认demo图（已注释） ============

  // 创建图，5个顶点
  LGraph lg;
  Init(&lg, 5);

  // 插入边（有向图）
  // 0 -> 1, 0 -> 2
  Insert(&lg, 0, 1, 1);
  Insert(&lg, 0, 2, 1);
  // 1 -> 3
  Insert(&lg, 1, 3, 1);
  // 2 -> 4
  Insert(&lg, 2, 4, 1);
  // 3 -> 4
  Insert(&lg, 3, 4, 1);

  // 从顶点0开始进行BFS遍历
  BFS(&lg, 0);

  // 从顶点0开始进行DFS遍历
  DFS(&lg, 0);

  // 销毁图
  Destroy(&lg);

  // ===============================================

  // ============ 手动创建图 ============
  // LGraph lg;
  // int vertexCount, edgeCount, start;
  //
  // // 输入顶点数
  // printf("Please input the number of vertices: ");
  // scanf("%d", &vertexCount);
  //
  // // 初始化图
  // Init(&lg, vertexCount);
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
  //   if (Insert(&lg, u, v, w) == ERROR) {
  //     printf("  Insert failed! Invalid vertex numbers or edge already
  //     exists.\n"); i--; // 重新输入这条边
  //   } else {
  //     printf("  Insert success.\n");
  //   }
  // }
  //
  // // 输入遍历起点
  // printf("\nPlease input the start vertex for BFS: ");
  // scanf("%d", &start);
  // BFS(&lg, start);
  //
  // printf("Please input the start vertex for DFS: ");
  // scanf("%d", &start);
  // DFS(&lg, start);
  //
  // // 销毁图
  // Destroy(&lg);
  // =====================================

  return 0;
}

// 递归DFS辅助函数
void DFS_Recursive(LGraph *lg, int v, bool *visited) {
  visited[v] = true;
  printf("%d", v);

  // 访问所有邻接顶点
  ENode *p = lg->a[v];
  while (p) {
    if (!visited[p->adjVex]) {
      printf(",");
      DFS_Recursive(lg, p->adjVex, visited);
    }
    p = p->nextArc;
  }
}

// BFS遍历
Status BFS(LGraph *lg, int start) {
  if (start < 0 || start >= lg->n)
    return ERROR;

  bool *visited = (bool *)malloc(sizeof(bool) * lg->n);
  for (int i = 0; i < lg->n; i++) {
    visited[i] = false;
  }

  Queue *q = InitQueue(lg->n);

  visited[start] = true;
  Enqueue(q, start);

  printf("BFS: %d", start);

  while (!IsEmpty(q)) {
    int v = Dequeue(q);

    // 访问v的所有邻接顶点
    ENode *p = lg->a[v];
    while (p) {
      if (!visited[p->adjVex]) {
        visited[p->adjVex] = true;
        Enqueue(q, p->adjVex);
        printf(",%d", p->adjVex);
      }
      p = p->nextArc;
    }
  }

  printf("\n");

  DestroyQueue(q);
  free(visited);

  return OK;
}

// DFS遍历
Status DFS(LGraph *lg, int start) {
  if (start < 0 || start >= lg->n)
    return ERROR;

  bool *visited = (bool *)malloc(sizeof(bool) * lg->n);
  for (int i = 0; i < lg->n; i++) {
    visited[i] = false;
  }

  printf("DFS: ");
  DFS_Recursive(lg, start, visited);
  printf("\n");

  free(visited);

  return OK;
}
