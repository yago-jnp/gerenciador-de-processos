#ifndef PROCESS_H
#define PROCESS_H

typedef enum
{
    PROCESS_READY,    // "PRONTO"
    PROCESS_RUNNING,  // "EM EXECUÇÃO"
    PROCESS_FINISHED, // "FINALIZADO"
} ProcessStatus;

typedef struct
{
    // Dados de Entrada
    int pid;        // ID numérico inteiro, positivo.
    char name[255]; // Identificação textual, sem espaços em branco.
    int priority;   // Valor inteiro de 1 a 5.
    int total_time; // Ciclos necessários para concluir a execução do processo.

    // Dados de Controle
    int remaining_time;   // Ciclos ainda necessários para conclusão do processo.
    int current_wait;     // Ciclos de espera desde a última inserção na fila de prontos
    int total_wait;       // Ciclos totais aguardando a CPU.
    int dynamic_priority; // Valor calculado para determinar a ordem de escalonamento.
    int quanta_used;      // Número de intervalos de execução concedidos ao processo.
    int created_at;       // Valor do relógio quando o processo utilizou a CPU pela primeira vez.
    int finished_at;      // Valor do relógio quando o processo concluiu sua execução.
    ProcessStatus status; // Situação atual do processo durante a simulação.
} Process;

Process create_process(int pid, const char *name, int priority, int total_time);

#endif
