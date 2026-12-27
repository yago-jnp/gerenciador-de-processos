# 02 - Arquitetura e Módulos

O enunciado exige **modularização**, **constantes simbólicas** e que as etapas 1 a 3 **não dependam da fila definitiva**. A divisão abaixo é uma **proposta**; ajuste nomes conforme a implementação.

## 1. Visão em camadas

```bash
┌─────────────────────────────────────────┐
│ interface   (menu, entrada, exibição)   │
├─────────────────────────────────────────┤
│ simulador   (relógio, ciclo, estados)   │
├───────────────┬─────────────────────────┤
│ escalonador   │ relatorio / eventos     │
│ (PD, regras)  │ (métricas, logs)        │
├───────────────┼─────────────────────────┤
│ fila          │ arquivo_processos       │
│ (vetor + BS)  │ (leitura/escrita)       │
├───────────────┴─────────────────────────┤
│ processo (structs, validação) · config  │
└─────────────────────────────────────────┘
```

## 2. Módulos e responsabilidades

| Módulo              | Arquivos                 | Responsabilidade única                                                                              | **Não** deve                        |
| ------------------- | ------------------------ | --------------------------------------------------------------------------------------------------- | ----------------------------------- |
| `config`            | `config.h`               | Constantes simbólicas                                                                               | Conter lógica                       |
| `processo`          | `processo.h/.c`          | `struct Processo`, estados, inicialização/reinício dos dados de controle, cálculo da PD, comparação | Conhecer fila ou arquivos           |
| `fila`              | `fila.h/.c`              | Fila de prioridades em vetor fixo, Bubble Sort, operações obrigatórias                              | Conhecer regras de simulação        |
| `arquivo_processos` | `arquivo_processos.h/.c` | Ler, validar e gravar o arquivo de processos                                                        | Imprimir menus                      |
| `escalonador`       | `escalonador.h/.c`       | Seleção, fim de quantum, conclusão, reinserção (Regras 1 a 7)                                       | Fazer E/S de arquivo                |
| `simulador`         | `simulador.h/.c`         | Relógio virtual, ciclo (7 passos), estado global, passo a passo e completo                          | Interagir com o usuário             |
| `eventos`           | `eventos.h/.c`           | Registrar eventos em `eventos.txt`                                                                  | Calcular métricas                   |
| `relatorio`         | `relatorio.h/.c`         | Calcular métricas e gerar `relatorio.txt`                                                           | Alterar o estado da simulação       |
| `interface`         | `interface.h/.c`         | Menu, leitura segura de entradas, exibição do estado/listagens                                      | Implementar regras de escalonamento |
| `main`              | `main.c`                 | Laço do menu e despacho                                                                             | Lógica de negócio                   |

## 3. Constantes simbólicas (`config.h`)

| Constante                           | Valor                      | Uso                                        |
| ----------------------------------- | -------------------------- | ------------------------------------------ |
| `MAX_PROCESSOS`                     | 100                        | Capacidade do vetor de processos e da fila |
| `TAM_NOME`                          | **[PREENCHER]** (ex.: 32)  | Tamanho máximo do nome + `'\0'`            |
| `TAM_LINHA`                         | **[PREENCHER]** (ex.: 256) | Buffer de leitura de linhas                |
| `PRIORIDADE_MIN` / `PRIORIDADE_MAX` | 1 / 5                      | Validação da prioridade base               |
| `COEF_PRIORIDADE`                   | 10                         | Coeficiente de `P`                         |
| `COEF_ESPERA`                       | 2                          | Coeficiente de `E`                         |
| `COEF_TEMPO_RESTANTE`               | 20                         | Numerador de `20 / R`                      |
| `ARQ_EVENTOS`                       | `"eventos.txt"`            | Nome do arquivo de eventos                 |
| `ARQ_RELATORIO`                     | `"relatorio.txt"`          | Nome do arquivo de relatório               |
| `QUANTUM_MIN`                       | 1                          | Validação do quantum                       |

Os coeficientes **devem permanecer fixos** (nenhuma opção do menu os altera), mas devem ser constantes nomeadas, não números soltos no código.

## 4. Desenvolvimento incremental (Etapas 1 a 3 sem a fila)

A seleção do próximo processo deve ficar atrás de **uma única interface** no escalonador, por exemplo:

```c
int escalonador_proximo(/* contexto */);   // devolve o processo a executar
void escalonador_devolver(/* contexto */); // reinsere processo que perdeu a CPU
```

- **Etapas 1 a 3:** implementação provisória que percorre o vetor de processos.
- **Etapa 4:** substituir apenas o corpo dessas funções pela fila definitiva.
- **Versão final:** a seleção ocorre **exclusivamente** pela fila (busca sequencial do maior PD é proibida como mecanismo de seleção).

> Remova todo o código provisório na versão final.

## 5. Convenções de código

- Indentação consistente (**[PREENCHER]**: 4 espaços ou tab).
- Nomes de funções com prefixo do módulo (`fila_inserir`, `processo_calcular_pd`).
- Funções curtas, com uma responsabilidade.
- Retorno de códigos de erro (enum) em vez de `exit()` dentro dos módulos.
- Comentários de cabeçalho em cada função pública (propósito, parâmetros, retorno).

## 6. Espaço para preenchimento

> **[PREENCHER]** Diagrama de módulos final / dependências reais: `________________`
> **[PREENCHER]** Convenção de commits e branches: `________________`
