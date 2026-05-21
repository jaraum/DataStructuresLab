//
// Created by wangjiacheng on 2026/5/21.
//

#ifndef DSEX_MGRAPH_H
#define DSEX_MGRAPH_H

#define OK 0
#define ERROR 1


typedef int ElemType;
typedef int Status;

typedef struct mGraph {
  ElemType **a;
  int n;
  int e;
  ElemType noEdge;
} MGraph;


Status Init(MGraph *mg, int nSize, ElemType noEdgeValue);
void Destroy(MGraph *mg);
Status Exist(MGraph *mg, int u, int v);
Status Insert(MGraph *mg, int u, int v, ElemType w);
Status Remove(MGraph *mg, int u, int v);


#endif // DSEX_MGRAPH_H
