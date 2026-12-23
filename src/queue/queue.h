#ifndef QUEUE_H
#define QUEUE_H

#include "../config/config.h"
#include "../process/process.h"

// Definição da estrutura
typedef struct
{
    Process items[MAX_PROCESSES];
    size_t size;
} Queue;

extern Queue queue;
extern Process finished_processes[MAX_PROCESSES];

// Protótipos (assinaturas) das funções
Queue init_queue(const Process items[], size_t size);
int is_empty_queue(Queue *q_ptr);
int is_full_queue(Queue *q_ptr);
int enqueue(Process process, Queue *q_ptr);
Process get_first_queue_process(Queue *q_ptr);
int dequeue(Queue *q_ptr, Process *removed_process);
void display_processes(Queue *q_ptr);

#endif
