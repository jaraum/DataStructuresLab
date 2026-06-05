# 实验三 图的存储、遍历与最短路径算法

## 一、实验原理及内容

本实验围绕有向带权图展开，分为三个部分：

1. `Ex3_1`：使用邻接矩阵存储图，并实现广度优先遍历 BFS 和深度优先遍历 DFS。
2. `Ex3_2`：使用邻接表存储图，并实现 BFS 和 DFS。
3. `Ex3_3`：在邻接表存储结构基础上，实现 Dijkstra 单源最短路径算法，求指定源点到目标点的最短路径。

图由顶点集合和边集合组成。邻接矩阵适合稠密图，判断两点之间是否存在边的时间复杂度为 `O(1)`，但空间复杂度为 `O(n^2)`。邻接表适合稀疏图，只保存实际存在的边，空间复杂度为 `O(n + e)`。BFS 借助队列按层访问顶点，DFS 借助递归沿路径深入访问顶点。Dijkstra 算法适用于边权非负的带权图，通过不断选择当前未确定顶点中距离源点最近的顶点，并用它松弛相邻边，逐步得到最短路径。

## 二、算法设计

### 1. 模块结构

本实验整体可分为以下模块：

```text
主程序 main
  |
  +-- 图初始化模块 Init
  |
  +-- 边操作模块
  |     +-- Exist：判断边是否存在
  |     +-- Insert：插入边
  |     +-- Remove：删除边
  |
  +-- 遍历模块
  |     +-- BFS：广度优先遍历
  |     +-- DFS：深度优先遍历
  |           +-- DFS_Recursive：递归访问邻接顶点
  |
  +-- 最短路径模块
  |     +-- Dijkstra：求源点到目标点最短路径
  |           +-- PrintPath：递归输出路径
  |
  +-- 辅助队列模块
        +-- InitQueue / Enqueue / Dequeue / IsEmpty / DestroyQueue
```

### 2. 数据传递方式

`main` 函数负责读取顶点数、边数、边信息和起点终点，然后通过结构体指针将图传递给各算法函数。

`Ex3_1` 中的图结构为：

```c
typedef struct mGraph {
  ElemType **a;       // 邻接矩阵
  int n;              // 顶点数
  int e;              // 边数
  ElemType noEdge;    // 无边标记
} MGraph;
```

`Ex3_2` 和 `Ex3_3` 中的图结构为：

```c
typedef struct eNode {
  int adjVex;             // 邻接点编号
  ElemType w;             // 边权
  struct eNode *nextArc;  // 下一条边
} ENode;

typedef struct lGraph {
  int n;       // 顶点数
  int e;       // 边数
  ENode **a;   // 邻接表头指针数组
} LGraph;
```

BFS 使用 `visited` 数组记录顶点是否访问过，并通过队列传递下一层待访问顶点。DFS 使用 `visited` 数组和递归调用栈保存访问状态。Dijkstra 使用 `dist` 数组保存源点到各顶点的当前最短距离，`visited` 数组表示该顶点最短距离是否已确定，`pre` 数组记录每个顶点在最短路径上的前驱。

### 3. 主要流程图

BFS 流程：

```text
开始
  |
输入起点 start，初始化 visited 数组和队列
  |
访问 start，将 start 入队
  |
队列是否为空？
  |-- 是 --> 结束
  |
  |-- 否 --> 队首顶点 v 出队
              |
              扫描 v 的所有邻接点
              |
              若邻接点未访问，则标记访问、输出、入队
              |
              返回“队列是否为空”
```

DFS 流程：

```text
开始
  |
输入起点 start，初始化 visited 数组
  |
调用 DFS_Recursive(start)
  |
访问当前顶点 v
  |
扫描 v 的所有邻接点
  |
若邻接点未访问，则递归 DFS_Recursive(邻接点)
  |
所有递归返回后结束
```

Dijkstra 流程：

```text
开始
  |
初始化 dist、visited、pre 数组，dist[source] = 0
  |
在未访问顶点中选择 dist 最小的顶点 u
  |
若不存在这样的 u 或 u 为 target，则停止
  |
标记 u 已访问
  |
遍历 u 的所有出边 u -> v
  |
若 dist[u] + w < dist[v]，则更新 dist[v] 和 pre[v]
  |
重复选择下一个最小顶点
  |
输出最短距离和路径
```

## 三、算法实现与分析

### 1. 邻接矩阵 BFS 核心算法

```c
Status BFS(MGraph *mg, int start) {
  if (start < 0 || start >= mg->n)
    return ERROR;  // 起点非法，直接返回

  bool *visited = (bool *) malloc(sizeof(bool) * mg->n);
  for (int i = 0; i < mg->n; i++) {
    visited[i] = false;  // 初始时所有顶点均未访问
  }

  Queue *q = InitQueue(mg->n);  // 创建辅助队列

  visited[start] = true;        // 访问起点
  Enqueue(q, start);            // 起点入队

  printf("BFS: %d", start);

  while (!IsEmpty(q)) {
    int v = Dequeue(q);         // 取出队首顶点

    for (int i = 0; i < mg->n; i++) {
      // 在邻接矩阵第 v 行中查找 v 的所有邻接点
      if (mg->a[v][i] != mg->noEdge && !visited[i]) {
        visited[i] = true;      // 标记邻接点已访问，避免重复入队
        Enqueue(q, i);          // 邻接点入队，等待继续扩展
        printf(",%d", i);
      }
    }
  }

  printf("\n");
  DestroyQueue(q);
  free(visited);
  return OK;
}
```

邻接矩阵 BFS 每访问一个顶点，都需要扫描该顶点对应的一整行矩阵，共扫描 `n` 行，每行 `n` 个元素，因此时间复杂度为 `O(n^2)`，辅助空间主要为 `visited` 数组和队列，为 `O(n)`。

### 2. 邻接表 DFS 核心算法

```c
void DFS_Recursive(LGraph *lg, int v, bool *visited) {
  visited[v] = true;       // 标记当前顶点已访问
  printf("%d", v);         // 输出当前顶点

  ENode *p = lg->a[v];     // 取得顶点 v 的第一条出边
  while (p) {
    if (!visited[p->adjVex]) {
      printf(",");
      // 若邻接点未访问，则递归访问该邻接点
      DFS_Recursive(lg, p->adjVex, visited);
    }
    p = p->nextArc;        // 继续检查下一条邻接边
  }
}

Status DFS(LGraph *lg, int start) {
  if (start < 0 || start >= lg->n)
    return ERROR;          // 起点非法

  bool *visited = (bool *) malloc(sizeof(bool) * lg->n);
  for (int i = 0; i < lg->n; i++) {
    visited[i] = false;    // 初始时所有顶点均未访问
  }

  printf("DFS: ");
  DFS_Recursive(lg, start, visited);
  printf("\n");

  free(visited);
  return OK;
}
```

邻接表 DFS 每个顶点最多访问一次，每条边最多检查一次，因此时间复杂度为 `O(n + e)`。辅助空间包括 `visited` 数组和递归调用栈，最坏情况下为 `O(n)`。

### 3. Dijkstra 核心算法

```c
void Dijkstra(LGraph *lg, int source, int target) {
  int *dist = (int *)malloc(lg->n * sizeof(int));     // 源点到各顶点的最短距离
  int *visited = (int *)malloc(lg->n * sizeof(int));  // 标记最短距离是否已确定
  int *pre = (int *)malloc(lg->n * sizeof(int));      // 记录最短路径前驱

  if (!dist || !visited || !pre || source < 0 || source >= lg->n ||
      target < 0 || target >= lg->n) {
    printf("Dijkstra failed: invalid vertex or insufficient memory.\n");
    free(dist);
    free(visited);
    free(pre);
    return;
  }

  for (int i = 0; i < lg->n; i++) {
    dist[i] = INF;       // 初始距离为无穷大
    visited[i] = 0;      // 初始时所有顶点未确定
    pre[i] = -1;         // 初始时无前驱
  }
  dist[source] = 0;      // 源点到自身距离为 0

  for (int i = 0; i < lg->n; i++) {
    int u = -1;
    int minDist = INF;

    // 从未确定顶点中选出 dist 最小的顶点
    for (int j = 0; j < lg->n; j++) {
      if (!visited[j] && dist[j] < minDist) {
        u = j;
        minDist = dist[j];
      }
    }

    if (u == -1)
      break;             // 剩余顶点均不可达

    visited[u] = 1;      // 顶点 u 的最短距离已确定
    if (u == target)
      break;             // 已找到目标顶点，可提前结束

    // 用 u 的所有出边进行松弛
    for (ENode *p = lg->a[u]; p; p = p->nextArc) {
      int v = p->adjVex;
      if (!visited[v] && dist[u] + p->w < dist[v]) {
        dist[v] = dist[u] + p->w;  // 更新更短距离
        pre[v] = u;                // 记录路径前驱
      }
    }
  }

  printf("Shortest path from %d to %d: ", source, target);
  if (dist[target] == INF) {
    printf("unreachable\n");
  } else {
    printf("cost = %d, path = ", dist[target]);
    PrintPath(pre, target);        // 根据 pre 数组递归输出路径
    printf("\n");
  }

  free(dist);
  free(visited);
  free(pre);
}
```

该实现未使用优先队列，而是每轮线性扫描所有顶点选择当前最小距离顶点，因此选择顶点部分复杂度为 `O(n^2)`。松弛边时，每条边最多被检查一次，复杂度为 `O(e)`。总时间复杂度为 `O(n^2 + e)`，通常记为 `O(n^2)`。辅助空间为 `dist`、`visited`、`pre` 三个数组，空间复杂度为 `O(n)`。

## 四、实验结果与结论

### 1. 测试数据一：邻接表 BFS/DFS

输入数据：

```text
5
5
0 1 1
0 2 1
1 3 1
2 4 1
3 4 1
0
0
```

运行结果：

```text
BFS: 0,2,1,4,3
DFS: 0,2,4,1,3
```

说明：邻接表插入边时采用头插法，因此顶点 `0` 的邻接点访问顺序为 `2, 1`，导致遍历结果与按输入顺序访问时不同，但仍符合 BFS 和 DFS 的算法规则。

### 2. 测试数据二：Dijkstra 最短路径

输入数据来自 `Ex3_3/test.txt`：

```text
10 18
0 1 4
0 2 8
0 7 15
1 2 2
1 3 5
1 8 20
2 3 5
2 4 9
2 7 4
3 4 1
3 5 7
4 5 3
4 9 12
5 6 2
6 9 4
7 6 10
7 8 6
8 9 5
0 9
```

运行结果：

```text
Shortest path from 0 to 9: cost = 19, path = 0 -> 1 -> 3 -> 4 -> 5 -> 6 -> 9
```

### 3. 邻接矩阵 BFS/DFS 结果补充说明

`Ex3_1` 的算法思想与 `Ex3_2` 相同，但底层存储结构改为邻接矩阵。使用相同图数据时，邻接矩阵遍历邻接点按顶点编号从小到大扫描，理论输出可写为：

```text
BFS: 0,1,2,3,4
DFS: 0,1,3,4,2
```

实际报告中可以根据你本地手动运行结果替换这一部分。

### 4. 实验结论

通过本实验可以看出，图的存储结构会直接影响算法的时间和空间开销。邻接矩阵结构简单，边存在性判断快，适合边较多的稠密图，但遍历时需要扫描完整矩阵，空间消耗较大。邻接表只保存实际边，适合稀疏图，BFS 和 DFS 的时间复杂度可达到 `O(n + e)`。

BFS 采用队列实现，访问顺序体现“由近到远、逐层扩展”的特点；DFS 采用递归实现，访问顺序体现“沿一条路径尽可能深入”的特点。Dijkstra 算法通过贪心策略逐步确定最短路径，适用于非负权有向图。本实验中的 Dijkstra 实现虽然没有使用优先队列，但逻辑清晰，能够正确输出源点到目标点的最短距离和路径。
