#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_SIZE 100

#include <stddef.h>

extern int quantum;

// Definição da estrutura
typedef struct
{
    int pid;          // ID numérico inteiro, positivo.
    char name[255];   // Identificação textual, sem espaços em branco.
    int priority;     // Valor inteiro de 1 a 5.
    int total_time;   // Ciclos necessários para concluir a execução do processo.
    int waiting_time; // Ciclos totais aguardando a CPU.
    int quanta_used;  //
    char status[20];  // “PRONTO”, “EM EXECUÇÃO”, “FINALIZADO”
} Process;

typedef struct
{
    Process items[QUEUE_SIZE];
    size_t size;
} Queue;

// Protótipos (assinaturas) das funções
Queue init_queue(const Process items[], size_t size);
Process create_process(const char *name, int priority, int total_time);
int enqueue(Process process, Queue *q_ptr);
int dequeue(Queue *q_ptr, size_t idx, Process *removed_process);
void display_processes(Queue *q_ptr);
void order_processes(Process v[], size_t size);

#endif
