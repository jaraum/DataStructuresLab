//
// Created by wangjiacheng on 2026/5/21.
//

#ifndef DSEX_LGRAPH_H
#define DSEX_LGRAPH_H

#define OK 0
#define ERROR 1

typedef int ElemType;
typedef int Status;

typedef struct eNode {
  int adjVex;
  ElemType w;
  struct eNode *nextArc;
} ENode;

typedef struct lGraph {
  int n;
  int e;
  ENode **a;
} LGraph;

#endif // DSEX_LGRAPH_H
