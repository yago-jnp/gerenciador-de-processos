typedef struct
{
    int pid;          // ID numérico inteiro, positivo.
    char name[255];   // Identificação textual, sem espaços em branco.
    int priority;     // Valor inteiro de 1 a 5.
    int total_time;   // Ciclos necessários para concluir a execução do processo.
    int waiting_time; // Ciclos totais aguardando a CPU.
    int quanta_used;  //
    char status[20];  // “PRONTO”, “EM EXECUÇÃO”, “FINALIZADO”
} Process;

typedef struct
{
    Process value;
    struct Node *next;
} Node;

typedef struct
{
    Node *head;
} Queue; // Inicializar a fila.

int is_empty(Queue queue)
{
    // código
} // Verificar se a fila está vazia.

int is_full(Queue queue)
{
    // código
} // Verificar se a fila está cheia.

int add(Process process, Queue queue)
{
    // código
} // Inserir um processo.

int remove(int pid, Queue queue)
{
    // código
} // Remover o primeiro processo.

Process get_first_process()
{
    // código
} // Consultar o primeiro processo sem removê-lo.

void display_processes(Queue queue)
{
    // while (*queue.head)
    // {
    //     printf("", *queue.head);
    // }
} // Exibir os elementos da fila na ordem de escalonamento.
