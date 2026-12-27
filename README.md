# Simulador de Gerenciamento de Processos de uma CPU

Projeto Integrador do curso de **Bacharelado em Ciência da Computação** (disciplinas _Linguagem de Programação I_ e _Laboratório de Linguagem de Programação I_, período letivo 2026.2) na Universidade Estadual da Paraíba — Campina Grande, desenvolvido em **C**.

> Professor responsável: Heron Aragão Monteiro.

---

## Índice

- [Simulador de Gerenciamento de Processos de uma CPU](#simulador-de-gerenciamento-de-processos-de-uma-cpu)
  - [Índice](#índice)
  - [Sobre o Projeto](#sobre-o-projeto)
  - [Funcionalidades](#funcionalidades)
  - [Resumo das regras de escalonamento](#resumo-das-regras-de-escalonamento)
  - [Tecnologias](#tecnologias)
  - [Estrutura do repositório](#estrutura-do-repositório)
  - [Como iniciar](#como-iniciar)
    - [Pré-requisitos](#pré-requisitos)
    - [Guia de instalação](#guia-de-instalação)
    - [Compilação](#compilação)
    - [Execução](#execução)
    - [Exemplo rápido de uso](#exemplo-rápido-de-uso)
  - [Documentação técnica](#documentação-técnica)
  - [Testes](#testes)
  - [Equipe](#equipe)
  - [Licença](#licença)

---

## Sobre o Projeto

Em uma CPU de núcleo único, apenas um processo executa por vez. Cabe ao sistema operacional decidir **qual** processo usa a CPU, **por quanto tempo** e **quando** cede espaço a outro. Essa decisão é o **escalonamento de processos**.

Este projeto simula essa atividade com uma **versão modificada do Round Robin**: cada processo recebe um intervalo máximo de CPU (o _quantum_), e a ordem de execução é definida por uma **fila de prioridades dinâmicas**, que considera a prioridade base, o tempo de espera e o tempo restante de cada processo.

**Objetivos de aprendizagem:** aplicar vetores, `struct`, funções, arquivos-texto, fila de prioridades, Bubble Sort e controle de estados de forma integrada, além de elaborar casos de teste e analisar resultados de diferentes configurações.

**Escopo da simulação**

| Considerado                                        | Fora do escopo                       |
| -------------------------------------------------- | ------------------------------------ |
| CPU com um único núcleo                            | Execução de processos reais do SO    |
| Todos os processos disponíveis desde o início      | Operações de entrada e saída         |
| Uma única fila de prioridades                      | Bloqueios e interrupções externas    |
| Tempo medido em ciclos discretos (relógio virtual) | Execução paralela                    |
|                                                    | Custo de tempo na troca de processos |

---

## Funcionalidades

- **Carregar** processos a partir de um arquivo-texto, com validação completa dos registros.
- **Listar** os dados originais dos processos carregados.
- **Salvar** os processos em arquivo-texto (formato compatível com o próprio carregamento), com confirmação antes de sobrescrever.
- **Definir o quantum** da simulação.
- **Executar um ciclo** por vez (modo passo a passo).
- **Executar a simulação completa** (continua a partir do estado atual, se já iniciada em passo a passo).
- **Exibir o estado atual**: relógio, quantum, processo em execução, fila ordenada com PD/espera/tempo restante, finalizados.
- **Exibir o relatório final** (somente após a conclusão da simulação).
- **Reiniciar a simulação** sem recarregar o arquivo, permitindo comparar quanta diferentes sobre o mesmo conjunto.
- **Gerar arquivos de saída**: `events.txt` (log cronológico) e `report.txt` (métricas individuais e gerais).
- **Tratamento de erros** para entradas, arquivos e operações inválidas, sem encerramento inesperado.

---

## Resumo das regras de escalonamento

Prioridade dinâmica, recalculada a cada inserção na fila (divisão em ponto flutuante):

```txt
PD = 10 × P + 2 × E + 20 / R
```

`P` = prioridade base (1 a 5) · `E` = tempo de espera atual · `R` = tempo restante de CPU.

**Desempate** (nesta ordem): maior `E` → menor `R` → entrou primeiro na fila.

A fila é um **vetor de tamanho fixo** mantido ordenado com **Bubble Sort**; o processo escolhido é sempre o **primeiro** da fila. Quando um quantum termina sem conclusão, o próximo processo é retirado **antes** de o anterior ser reinserido, evitando dois quanta consecutivos enquanto houver concorrência.

Detalhes completos em [`docs/04-scheduling.md`](docs/04-scheduling.md).

---

## Tecnologias

| Item                                                                     | Uso                                    |
| ------------------------------------------------------------------------ | -------------------------------------- |
| **Linguagem C** (padrão C99 ou superior)                                 | Linguagem obrigatória do projeto       |
| **GCC**                                                                  | Compilação                             |
| **Biblioteca padrão C** (`stdio.h`, `string.h`, `stdlib.h`, `stdbool.h`) | Entrada/saída, arquivos-texto, strings |
| **Make** _(opcional)_                                                    | Automação da compilação                |
| **Git**                                                                  | Controle de versão                     |

**Restrições do projeto:** sem `malloc`/`calloc`/`realloc`/`free`, sem filas circulares, sem listas encadeadas, sem threads e sem bibliotecas externas de estruturas de dados. Capacidade máxima de 100 processos, definida por constante simbólica.

---

## Estrutura do repositório

> Organização **sugerida**; ajuste conforme a implementação final.

```bash
.
├── README.md
├── LICENSE
├── Makefile                 # Automação da compilação e execução
├── build/                   # Arquivos compilados e executável (gerado pelo Make)
│   ├── obj/                 # Arquivos objeto (.o) e dependências (.d)
│   └── main (ou main.exe)   # Executável final
├── input/                   # Arquivos de dados da simulação
├── output/                  # Arquivos gerados pela simulação (events.txt e report.txt)
├── docs/                    # Documentação técnica
├── src/                     # Código-fonte (.c e .h) e subpastas de módulos
└── tests/                   # Arquivos e casos de teste
```

---

## Como iniciar

### Pré-requisitos

- Compilador C compatível com C99 ou superior (**GCC** 9+ ou **Clang**).
- **Git** para clonar o repositório.
- **Make** (opcional).
- Terminal com suporte a UTF-8 (recomendado).

Verifique a instalação:

```bash
gcc --version
git --version
make --version   # opcional
```

### Guia de instalação

**1. Instale o compilador**

| Sistema       | Comando                                                                                      |
| ------------- | -------------------------------------------------------------------------------------------- |
| Debian/Ubuntu | `sudo apt update && sudo apt install build-essential git`                                    |
| Fedora        | `sudo dnf install gcc make git`                                                              |
| macOS         | `xcode-select --install`                                                                     |
| Windows       | Instale o [MSYS2/MinGW-w64](https://www.msys2.org/) ou use o WSL com as instruções do Ubuntu |

**2. Clone o repositório**

```bash
git clone https://github.com/yago-jnp/gerenciador-de-processos.git
cd gerenciador-de-processos
```

### Compilação

Com o **Make** instalado, execute na raiz do projeto:

```bash
make              # Linux/macOS (ou apenas "make all")
mingw32-make      # Windows (MinGW)
```

Para limpar os arquivos compilados (apaga a pasta `build/`):

```bash
make clean         # Linux/macOS
mingw32-make clean # Windows
```

> **Compilação manual (sem Make):** Caso prefira compilar diretamente com o GCC, inclua a pasta `src` nos headers e todos os arquivos `.c` (incluindo subpastas):
>
> ```bash
> mkdir -p build
> gcc -Wall -Wextra -Isrc src/*.c src/*/*.c -o build/main
> ```

### Execução

Você pode compilar e executar automaticamente em um único passo:

```bash
make run          # Linux/macOS
mingw32-make run  # Windows
```

Ou executar o binário gerado diretamente:

```bash
./build/main      # Linux/macOS
build\main.exe    # Windows
```

### Exemplo rápido de uso

1. Crie `data/processes.txt` (um processo por linha: `PID Nome Prioridade TempoCPU`):

   ```txt
   1 Editor 5 12
   2 Navegador 2 6
   3 Terminal 1 8
   4 Compilador 4 15
   5 Calculadora 3 4
   ```

2. No menu, escolha `1` (carregar), informe `processes.txt`.
3. Escolha `4` e defina o quantum (por exemplo, `3`).
4. Escolha `6` para executar a simulação completa.
5. Escolha `8` para ver o relatório; confira também `events.txt` e `report.txt`.

> **[PREENCHER]** Capturas de tela ou trecho de saída real do programa.

---

## Documentação técnica

| Documento                                                         | Conteúdo                                                                    |
| ----------------------------------------------------------------- | --------------------------------------------------------------------------- |
| [01 - Requisitos](docs/01-requirements.md)                        | Escopo, restrições, requisitos funcionais e não funcionais                  |
| [02 - Arquitetura e módulos](docs/02-architecture.md)             | Divisão em módulos, responsabilidades, constantes simbólicas                |
| [03 - Estruturas de dados](docs/03-data-structures.md)            | `struct`, estados e transições, dados originais vs. controle                |
| [04 - Escalonamento](docs/04-scheduling.md)                       | Prioridade dinâmica, desempate, regras, ciclo e relógio, exemplo verificado |
| [05 - Fila de prioridades](docs/05-priority-queue.md)             | Vetor fixo, operações, inserção, remoção, Bubble Sort                       |
| [06 - Arquivos](docs/06-file-handling.md)                         | Formatos de `processes.txt`, `events.txt` e `report.txt`                    |
| [07 - Métricas](docs/07-metrics.md)                               | Fórmulas e invariantes de verificação                                       |
| [08 - Interface e validação](docs/08-interface-and-validation.md) | Menu, regras de uso e tratamento de erros                                   |
| [09 - Plano de testes](docs/09-test-plan.md)                      | Casos obrigatórios, valores esperados, tabela de resultados                 |
| [10 - Desenvolvimento](docs/10-development.md)                    | Etapas, cronograma, entregáveis e checklist                                 |
| [11 - Decisões de projeto](docs/11-design-decisions.md)           | Pontos ambíguos do enunciado e decisões adotadas                            |

---

## Testes

Os casos de teste, entradas e resultados estão descritos em [`docs/09-test-plan.md`](docs/09-test-plan.md). Os arquivos de entrada ficam em `tests/inputs/` e as saídas das simulações em `outputs/`, identificadas pelo conjunto de processos e pelo quantum.

---

## Equipe

| Nome                              | GitHub                                                          | Contato                                                       |
| --------------------------------- | --------------------------------------------------------------- | ------------------------------------------------------------- |
| Daniel Martins Cordeiro           | [danielmc2409](https://github.com/danielmc2409)                 | [danielmc2409@gmail.com](mailto:danielmc2409@gmail.com)       |
| Danilo Guedes da Silva            | [daniloguedesdsv-a11y](https://github.com/daniloguedesdsv-a11y) | [daniloguedesdsv@gmail.com](mailto:daniloguedesdsv@gmail.com) |
| Yago Jordas do Nascimento Pereira | [yago-jnp](https://github.com/yago-jnp)                         | [yago.jnp.dev@gmail.com](mailto:yago.jnp.dev@gmail.com)       |

---

## Licença

Distribuído sob a licença **MIT**. Consulte o arquivo [`LICENSE`](LICENSE) para o texto completo.
