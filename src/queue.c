#include "queue.h"
#include <stdlib.h>

void queue_init(TransactionQueue* q) {
    q->front = q->rear = NULL;
    q->size = 0;
    q->is_shutdown = 0;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->cond_not_empty, NULL);
}

void enqueue(TransactionQueue* q, Transaction trans) {
    pthread_mutex_lock(&q->lock);
    
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->trans = trans;
    newNode->next = NULL;
    
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->size++;
    
    pthread_cond_signal(&q->cond_not_empty);
    pthread_mutex_unlock(&q->lock);
}

Transaction dequeue(TransactionQueue* q) {
    pthread_mutex_lock(&q->lock);
    
    while (q->front == NULL && !q->is_shutdown) {
        pthread_cond_wait(&q->cond_not_empty, &q->lock);
    }
    
    if (q->is_shutdown && q->front == NULL) {
        pthread_mutex_unlock(&q->lock);
        Transaction empty = {0}; // Return empty trans to let worker exit
        return empty;
    }
    
    Node* temp = q->front;
    Transaction trans = temp->trans;
    
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    q->size--;
    
    free(temp);
    pthread_mutex_unlock(&q->lock);
    return trans;
}

void queue_destroy(TransactionQueue* q) {
    pthread_mutex_destroy(&q->lock);
    pthread_cond_destroy(&q->cond_not_empty);
    // Cleanup remaining nodes if any
    while (q->front != NULL) {
        Node* temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
}
