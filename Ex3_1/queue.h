//
// Created by wangjiacheng on 2026/5/21.
//

#ifndef DSEX_QUEUE_H
#define DSEX_QUEUE_H

#include "mgraph.h"

// 队列结构定义
typedef struct {
  int *data;
  int front;
  int rear;
  int size;
} Queue;

// 队列操作函数声明
Queue *InitQueue(int size);
void Enqueue(Queue *q, int value);
int Dequeue(Queue *q);
int IsEmpty(Queue *q);
void DestroyQueue(Queue *q);

#endif // DSEX_QUEUE_H
