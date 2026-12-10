
#include <string.h>
#include <stdio.h>

#include "../include/queue.h"

int quantum = 2;

Queue init_queue(const Process items[], size_t size)
{
    Queue queue = {.size = size};

    if (items != NULL)
    {
        if (size > QUEUE_SIZE)
        {
            size = QUEUE_SIZE;
            queue.size = size;
        }
        memcpy(queue.items, items, size * sizeof(Process));
    }

    return queue;
} // Inicializa a fila.

Process create_process(const char *name, int priority, int total_time)
{
    static int next_pid = 1;

    Process p = {
        .pid = next_pid++,
        .priority = priority,
        .total_time = total_time,
        .waiting_time = 0,
        .quanta_used = 0,
        .status = "PRONTO"};

    // Evita buffer overflow
    strncpy(p.name, name, sizeof(p.name) - 1);
    p.name[sizeof(p.name) - 1] = '\0';

    return p;
}

int enqueue(Process process, Queue *q_ptr)
{
    if (q_ptr->size >= QUEUE_SIZE)
        return 0;

    q_ptr->items[q_ptr->size] = process;
    q_ptr->size++;

    return 1;
} // Adiciona um processo ao final da fila.

int dequeue(Queue *q_ptr, size_t idx, Process *removed_process)
{
    if (q_ptr->size == 0 || idx >= q_ptr->size)
        return 0;

    if (removed_process != NULL)
        *removed_process = q_ptr->items[idx];

    for (size_t i = idx; i < q_ptr->size - 1; i++)
        q_ptr->items[i] = q_ptr->items[i + 1];

    q_ptr->size--;

    return 1;
} // Remove o primeiro processo ou um processo determinado.

/*
Process get_first_process(Queue queue)
{
    return (is_empty(queue) ? NULL : (*(queue.head)).value);
} // Consultar o primeiro processo sem removê-lo.
*/

void display_processes(Queue *q_ptr)
{
    printf("PID\tNome\tPrioridade\tTempo de CPU\tTempo de Espera\tQuanta Recebidos\tStatus\n");

    if (q_ptr->size != 0)
    {
        for (size_t i = 0; i < q_ptr->size; i++)
        {
            Process p = q_ptr->items[i];
            printf("%d\t%s\t%d\t%d\t%d\t%d\t%s\n", p.pid, p.name, p.priority, p.total_time, p.waiting_time, p.quanta_used, p.status);
        }
    }
} // Exibir os elementos da fila na ordem de escalonamento.

static double calculate_pd(Process p)
{
    // PD = 10 × P + 2 × E + 20 / R
    int remaining_time = p.total_time - (p.quanta_used * quantum); // Se um processo finalizou, então ele não faz mais parte da fila.
    return 10 * p.priority + 2 * p.waiting_time + 20 / remaining_time;
} // Retorna o valor da Prioridade Dinâmica (PD).

static int should_swap(Process current, Process next)
{
    double pd_current = calculate_pd(current);
    double pd_next = calculate_pd(next);

    if (pd_current != pd_next)
        return pd_current < pd_next;

    // Critérios de desempate:

    // 1. Maior tempo de espera atual.
    if (current.waiting_time != next.waiting_time)
        return current.waiting_time < next.waiting_time;

    // 2. Menor tempo restante de CPU.
    int rem_current = current.total_time - current.waiting_time;
    int rem_next = next.total_time - next.waiting_time;

    if (rem_current != rem_next)
        return rem_current > rem_next;

    // 3. Empate total: retorna 0 para manter a ordem original (estabilidade)
    return 0;
} // Retorna 1 caso os processos devam ser trocados, senão devolve 0. Inclui critérios de desempate.

void order_processes(Process items[], size_t size)
{
    if (size < 2)
        return;

    for (size_t i = 0; i < size - 1; i++)
    {
        int swapped = 0;
        for (size_t j = 0; j < size - i - 1; j++)
        {
            if (should_swap(items[j], items[j + 1]))
            {
                Process temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
} // Ordena processos a partir do algoritmo Bubble Sort decrescente
