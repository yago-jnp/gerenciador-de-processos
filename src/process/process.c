#include <string.h>

#include "process.h"
#include "../config/config.h"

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

    return p;
} // Cria e retorna um processo.
