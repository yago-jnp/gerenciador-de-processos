# 03 - Estruturas de Dados

Todas as estruturas têm **tamanho fixo** (sem alocação dinâmica).

## 1. Dados do processo

### 1.1 Dados de entrada (originais, imutáveis durante a simulação)

| Campo             | Tipo sugerido    | Regra                            |
| ----------------- | ---------------- | -------------------------------- |
| `pid`             | `int`            | Inteiro positivo e único         |
| `nome`            | `char[TAM_NOME]` | Sem espaços, não vazio           |
| `prioridade_base` | `int`            | 1 a 5 (maior = mais prioritário) |
| `tempo_total_cpu` | `int`            | Inteiro positivo (ciclos)        |

### 1.2 Dados de controle (reiniciáveis)

| Campo                        | Tipo sugerido         | Descrição                                                         | Valor inicial              |
| ---------------------------- | --------------------- | ----------------------------------------------------------------- | -------------------------- |
| `tempo_restante`             | `int`                 | Ciclos que faltam                                                 | `tempo_total_cpu`          |
| `espera_atual`               | `int`                 | Espera desde a última inserção na fila; zerada ao ser selecionado | 0                          |
| `espera_acumulada`           | `int`                 | Total de ciclos esperando; nunca zera durante a simulação         | 0                          |
| `prioridade_dinamica`        | `double`              | Resultado de `PD`                                                 | calculada na inserção      |
| `instante_primeira_execucao` | `int`                 | Relógio na primeira vez na CPU                                    | `-1` (não executou)        |
| `instante_finalizacao`       | `int`                 | Relógio ao concluir                                               | `-1`                       |
| `quanta_recebidos`           | `int`                 | Intervalos concedidos                                             | 0                          |
| `estado`                     | `enum`                | Ver seção 2                                                       | `PRONTO`                   |
| `ordem_entrada_fila`         | `unsigned long`/`int` | Contador crescente para o último critério de desempate            | atribuído em cada inserção |

Atributos extras são permitidos se necessários (ex.: ordem de finalização).

> **Recomendação:** separar logicamente os dados originais dos de controle (duas `struct` aninhadas ou dois vetores paralelos). Assim, **reiniciar** a simulação é uma função que zera apenas o controle, e **salvar** processos nunca grava dados de controle.

### 1.3 Esboço (ilustrativo)

```c
typedef enum { PRONTO, EM_EXECUCAO, FINALIZADO } EstadoProcesso;

typedef struct {
    int  pid;
    char nome[TAM_NOME];
    int  prioridade_base;
    int  tempo_total_cpu;
} DadosProcesso;

typedef struct {
    int    tempo_restante;
    int    espera_atual;
    int    espera_acumulada;
    double prioridade_dinamica;
    int    instante_primeira_execucao;
    int    instante_finalizacao;
    int    quanta_recebidos;
    int    ordem_entrada_fila;
    EstadoProcesso estado;
} ControleProcesso;

typedef struct {
    DadosProcesso    dados;
    ControleProcesso controle;
} Processo;
```

## 2. Estados e transições

Cada processo está em **exatamente um** estado.

| Estado        | Significado                    |
| ------------- | ------------------------------ |
| `PRONTO`      | Aguarda na fila de prioridades |
| `EM_EXECUCAO` | Usa a CPU                      |
| `FINALIZADO`  | Concluiu todos os ciclos       |

```bash
        selecionado pelo escalonador
 PRONTO ───────────────────────────────▶ EM_EXECUCAO
   ▲                                        │   │
   │  esgotou quantum sem concluir          │   │ tempo restante = 0
   └────────────────────────────────────────┘   ▼
                                           FINALIZADO  (não retorna)
```

- Se não houver outros prontos ao fim do quantum, o processo **permanece** `EM_EXECUCAO` e inicia novo quantum (sem passar pela fila).
- `FINALIZADO` é terminal na simulação corrente.

## 3. Coleção de processos

| Elemento                   | Tipo                | Observação                |
| -------------------------- | ------------------- | ------------------------- |
| `processos[MAX_PROCESSOS]` | vetor de `Processo` | Mantém a ordem do arquivo |
| `total_processos`          | `int`               | Quantidade carregada      |

Opção de projeto: a fila guardar **índices** (`int`) para o vetor de processos, em vez de cópias de `Processo`. Isso evita inconsistência entre cópias e simplifica a atualização do tempo de espera. Registre a escolha em [11 - Decisões](11-design-decisions.md).

## 4. Estado global da simulação

| Campo                              | Descrição                                             |
| ---------------------------------- | ----------------------------------------------------- |
| `relogio`                          | Inteiro, inicia em 0                                  |
| `quantum`                          | Inteiro positivo definido pelo usuário                |
| `quantum_restante`                 | Ciclos restantes do quantum atual                     |
| `indice_em_execucao`               | Processo na CPU (ou valor sentinela `-1`)             |
| `finalizados`                      | Contador de processos concluídos                      |
| `ordem_finalizacao[MAX_PROCESSOS]` | PIDs na ordem em que terminaram                       |
| `total_quanta`                     | Total de quanta concedidos                            |
| `fase`                             | `SEM_DADOS` / `PRONTA` / `EM_ANDAMENTO` / `CONCLUIDA` |
| `proxima_ordem_fila`               | Contador para `ordem_entrada_fila`                    |

A **fase** concentra as regras de bloqueio (carregar, definir quantum, relatório). Ver [08 - Interface](08-interface-and-validation.md).

## 5. Espaço para preenchimento

> **[PREENCHER]** Definição final das `struct` (copiar do código): `________________`
> **[PREENCHER]** Justificativa de decisões de modelagem: `________________`
