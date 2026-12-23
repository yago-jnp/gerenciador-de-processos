#include <string.h>

#include "process.h"
#include "../config/config.h"

// Retorna o valor da Prioridade Dinâmica (PD).
static double calculate_pd(Process p)
{
    // PD = 10 × P + 2 × E + 20 / R
    return PRIORITY_WEIGHT * p.priority +
           CURRENT_WAIT_WEIGHT * p.current_wait +
           (double)REMAINING_TIME_WEIGHT / p.remaining_time;
}

// Cria e retorna um processo.
Process create_process(int pid, const char *name, int priority, int total_time)
{
    Process p = {
        .pid = pid,
        .priority = priority,
        .total_time = total_time,

        .remaining_time = total_time,
        .current_wait = 0,
        .total_wait = 0,
        .quanta_used = 0,
        .status = PROCESS_READY,
        .created_at = cycles};

    // Evita buffer overflow
    strncpy(p.name, name, sizeof(p.name) - 1);
    p.name[sizeof(p.name) - 1] = '\0';

    p.dynamic_priority = calculate_pd(p);

    return p;
}