#include <stdio.h>
#include "config/config.h"
#include "process/process.h"
#include "queue/queue.h"
#include "scheduler/scheduler.h"

void display_instructions();
void display_menu();
void pause();
void clear();

void execute_option(int choice);
void update_quantum(int *quantum);

int quantum = 2;
int cycles = 0;

int main()
{
    display_instructions();
    pause();
    clear();

    int choice;

    do
    {
        display_menu();

        printf("Opção: ");
        scanf("%d", &choice);

        execute_option(choice);
        pause();
        clear();
    } while (choice != 0);

    printf("Programa encerrado!\n");

    return 0;
}

void display_instructions()
{
    printf("----- Instruções Iniciais -----\n");
    printf("1. CPU de um núcleo\n");
    printf("2. Quantum padrão: %u\n", quantum);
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
        printf("Reiniciando simulaçãao...\n");
        break;
    case 0:
        printf("Encerrando programa...\n");
        break;
    default:
        printf("Valor inválido!\n");
    }
}

void update_quantum(int *quantum)
{
    printf("Quantum atual: %u\n", *quantum);

    int new_value;
    do
    {
        printf("> Digite o novo valor (em ms): ");
        scanf("%u", &new_value);
    } while (new_value < 1);

    *quantum = new_value;
}
