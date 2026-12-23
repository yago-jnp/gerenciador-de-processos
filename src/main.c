#include <stdio.h>
#include <string.h>

#include "config/config.h"
#include "process/process.h"
#include "queue/queue.h"

void pause();
void clear();

void display_instructions();
void display_menu();

void execute_option(int choice);
void update_quantum(int *quantum_ptr);
void reset(int *quantum_ptr, Queue *queue_ptr);

int main()
{
    clear();
    display_instructions();
    pause();
    clear();

    int choice;

    display_menu();

    printf("Opção: ");
    scanf("%d", &choice);

    while (choice != 0)
    {
        execute_option(choice);
        pause();
        clear();

        display_menu();

        printf("Opção: ");
        scanf("%d", &choice);
    }

    printf("Programa encerrado!\n");

    return 0;
}

void display_instructions()
{
    printf("----- Instruções Iniciais -----\n");
    printf("1. CPU de um núcleo\n");
    printf("2. Quantum padrão: %d\n", quantum);
}

void display_menu()
{
    printf(
        "===================================\n"
        "  CPU - GERENCIADOR DE PROCESSOS\n"
        "===================================\n"
        "1 - Carregar processos de arquivo\n"
        "2 - Listar processos carregados\n"
        "3 - Salvar processos em arquivo\n"
        "4 - Definir quantum\n"
        "5 - Executar um ciclo da simulação\n"
        "6 - Executar simulação completa\n"
        "7 - Exibir estado atual do sistema\n"
        "8 - Exibir relatório de resultados\n"
        "9 - Reiniciar simulação\n"
        "0 - Encerrar programa\n");
}

void clear()
{
    printf("\033[H\033[2J\033[3J");
    fflush(stdout);
}

void pause()
{
    // Limpa o '\n' deixado pelo scanf no buffer
    while (getchar() != '\n')
        ;
    printf("Pressione Enter para continuar...");
    while (getchar() != '\n')
        ;
}

void execute_option(int choice)
{
    switch (choice)
    {
    case 1:
        printf("Carregando processos de arquivo...\n");
        break;
    case 2:
        printf("Listando processos carregados...\n");
        break;
    case 3:
        printf("Salvando processos em arquivo...\n");
        break;
    case 4:
        update_quantum(&quantum);
        break;
    case 5:
        printf("Executando um ciclo da simulação...\n");
        break;
    case 6:
        printf("Executando simulação completa...\n");
        break;
    case 7:
        printf("Exibindo estado atual do sistema...\n");
        break;
    case 8:
        printf("Exibindo relatório de resultados...\n");
        break;
    case 9:
        printf("Reiniciando simulação...\n");
        reset(&quantum, &queue);
        break;
    default:
        printf("Valor inválido!\n");
    }
}

// Opção 4: atualizar quantum
void update_quantum(int *quantum_ptr)
{
    printf("Quantum atual: %d\n", *quantum_ptr);

    int new_value;
    do
    {
        printf("> Digite o novo valor (em ms): ");
        scanf("%d", &new_value);
    } while (new_value < 1);

    *quantum_ptr = new_value;
}

// Opção 9: encerrar programa
void reset(int *quantum_ptr, Queue *queue_ptr)
{
    *quantum_ptr = 2;

    memcpy(queue_ptr->items + (sizeof(queue_ptr->items) / sizeof(Process)), finished_processes, sizeof(finished_processes));
    queue_ptr->size += sizeof(finished_processes) / sizeof(Process);

    for (size_t i = 0; i < queue_ptr->size; i++)
    {
        Process p = queue_ptr->items[i];
        queue_ptr->items[i] = create_process(p.pid, p.name, p.priority, p.total_time);
    }
}
