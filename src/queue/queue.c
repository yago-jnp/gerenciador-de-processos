#include <stdio.h>
#include <string.h>

#include "queue.h"
#include "../scheduler/scheduler.h"

// Inicializa a fila.
Queue init_queue(const Process items[], size_t size)
{
    Queue queue = {.size = size};

    if (items != NULL)
    {
        if (size > MAX_PROCESSES)
        {
            size = MAX_PROCESSES;
            queue.size = size;
        }
        memcpy(queue.items, items, size * sizeof(Process));
    }

    return queue;
}

// Verifica se a fila está vazia.
int is_empty_queue(Queue *q_ptr)
{
    return q_ptr->size == 0;
}

// Verifica se a fila está cheia.
int is_full_queue(Queue *q_ptr)
{
    return q_ptr->size == MAX_PROCESSES;
}

// Adiciona um processo ao final da fila.
int enqueue(Process process, Queue *q_ptr)
{
    if (is_full_queue(q_ptr))
        return 0;

    q_ptr->items[q_ptr->size] = process;
    q_ptr->size++;

    order_processes(q_ptr->items, q_ptr->size);

    return 1;
}

// Devolve o primeiro processo da fila.
Process get_first_queue_process(Queue *q_ptr)
{
    return q_ptr->items[0];
}

// Remove o primeiro processo.
int dequeue(Queue *q_ptr, Process *removed_process)
{
    if (is_empty_queue(q_ptr))
        return 0;

    if (removed_process != NULL)
        *removed_process = q_ptr->items[0];

    for (size_t i = 0; i < q_ptr->size - 1; i++)
        q_ptr->items[i] = q_ptr->items[i + 1];

    q_ptr->size--;

    return 1;
}

// Função auxiliar para converter status (ENUM) em string.
static const char *status_to_string(ProcessStatus status)
{
    switch (status)
    {
    case PROCESS_READY:
        return "Pronto";
    case PROCESS_RUNNING:
        return "Executando";
    case PROCESS_FINISHED:
        return "Finalizado";
    default:
        return "Desconhecido";
    }
}

// Exibir os elementos da fila na ordem de escalonamento.
void display_processes(Queue *q_ptr)
{
    if (is_empty_queue(q_ptr))
        return;

    printf("%-6s %-15s %-12s %-14s %-17s %-18s %-12s\n",
           "PID", "Nome", "Prioridade", "Tempo de CPU",
           "Tempo de Espera", "Quanta Recebidos", "Status");

    for (size_t i = 0; i < q_ptr->size; i++)
    {
        Process p = q_ptr->items[i];
        printf("%-6d %-15s %-12d %-14d %-17d %-18d %-12s\n",
               p.pid, p.name, p.priority, p.total_time,
               p.current_wait, p.quanta_used, status_to_string(p.status));
    }
}
