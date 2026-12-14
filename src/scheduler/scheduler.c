#include "../config/config.h"
#include "scheduler.h"

static double calculate_pd(Process p)
{
    // PD = 10 × P + 2 × E + 20 / R
    int remaining_time = (p.total_time - p.current_wait) / quantum;
    // Se um processo finalizou, então ele não faz mais parte da fila.
    return PRIORITY_WEIGHT * p.priority + CURRENT_WAIT_WEIGHT * p.current_wait + REMAINING_TIME_WEIGHT / remaining_time;
} // Retorna o valor da Prioridade Dinâmica (PD).

static int should_swap(Process current, Process next)
{
    double pd_current = calculate_pd(current);
    double pd_next = calculate_pd(next);

    if (pd_current != pd_next)
        return pd_current < pd_next;

    // Critérios de desempate:

    // 1. Maior tempo de espera atual.
    if (current.current_wait != next.current_wait)
        return current.current_wait < next.current_wait;

    // 2. Menor tempo restante de CPU.
    int rem_current = current.total_time - current.current_wait;
    int rem_next = next.total_time - next.current_wait;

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
