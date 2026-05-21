//
// Created by wangjiacheng on 2026/5/21.
//

#include "queue.h"
#include <stdlib.h>

// 初始化队列
Queue *InitQueue(int size) {
  Queue *q = (Queue *) malloc(sizeof(Queue));
  q->data = (int *) malloc(sizeof(int) * size);
  q->front = 0;
  q->rear = 0;
  q->size = size;
  return q;
}

// 入队
void Enqueue(Queue *q, int value) {
  q->data[q->rear] = value;
  q->rear = (q->rear + 1) % q->size;
}

// 出队
int Dequeue(Queue *q) {
  int value = q->data[q->front];
  q->front = (q->front + 1) % q->size;
  return value;
}

// 判队列是否为空
int IsEmpty(Queue *q) {
  return q->front == q->rear;
}

// 释放队列
void DestroyQueue(Queue *q) {
  free(q->data);
  free(q);
}
