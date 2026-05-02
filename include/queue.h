#ifndef QUEUE_H
#define QUEUE_H

#include "transaction.h"
#include <pthread.h>

typedef struct Node {
    Transaction trans;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
    int size;
    pthread_mutex_t lock;
    pthread_cond_t cond_not_empty;
    int is_shutdown;
} TransactionQueue;

void queue_init(TransactionQueue* q);
void enqueue(TransactionQueue* q, Transaction trans);
Transaction dequeue(TransactionQueue* q);
void queue_destroy(TransactionQueue* q);

#endif // QUEUE_H
