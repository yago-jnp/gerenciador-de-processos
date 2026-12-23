#include "../config/config.h"
#include "scheduler.h"

// Determina se os processos devem ser trocados ou não. Inclui critérios de desempate.
static int should_swap(Process current, Process next)
{
    if (current.dynamic_priority != next.dynamic_priority)
        return current.dynamic_priority < next.dynamic_priority;

    // Critérios de desempate:

    // 1. Maior tempo de espera atual.
    if (current.current_wait != next.current_wait)
        return current.current_wait < next.current_wait;

    // 2. Menor tempo restante de CPU.
    if (current.remaining_time != next.remaining_time)
        return current.remaining_time > next.remaining_time;

    // 3. Empate total: retorna 0 para manter a ordem original
    return 0;
}

// Ordena processos a partir do algoritmo Bubble Sort decrescente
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
}
