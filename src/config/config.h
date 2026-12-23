#ifndef CONFIG_H
#define CONFIG_H

#define MAX_PROCESSES 100

#define MIN_PRIORITY 1
#define MAX_PRIORITY 5

#define PRIORITY_WEIGHT 10
#define CURRENT_WAIT_WEIGHT 2
#define REMAINING_TIME_WEIGHT 20

#define INITIAL_QUANTUM 2

extern int cycles;
extern int quantum;

// tamanho do nome,
// tolerância de double,
// nomes dos arquivos

#endif
