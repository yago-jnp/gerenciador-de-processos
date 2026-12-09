# 06 - Arquivos

O sistema usa três arquivos-texto:

| Arquivo                                                 | Operações         | Finalidade                        |
| ------------------------------------------------------- | ----------------- | --------------------------------- |
| Arquivo de processos (nome livre, ex.: `processos.txt`) | Leitura e escrita | Dados originais dos processos     |
| `eventos.txt`                                           | Escrita           | Registro cronológico da simulação |
| `relatorio.txt`                                         | Escrita           | Resultados e métricas             |

## 1. Arquivo de processos

### 1.1 Formato

Uma linha por processo, campos separados por **espaços em branco**, nesta ordem:

```
PID Nome PrioridadeBase TempoTotalCPU
```

Exemplo:

```
1 Editor 5 12
2 Navegador 2 6
3 Terminal 1 8
4 Compilador 4 15
5 Calculadora 3 4
```

| Campo              | Regra de validação             |
| ------------------ | ------------------------------ |
| PID                | Inteiro > 0 e único no arquivo |
| Nome               | Não vazio; sem espaços         |
| Prioridade base    | Inteiro de 1 a 5               |
| Tempo total de CPU | Inteiro > 0                    |

### 1.2 Leitura

- O usuário informa o nome do arquivo.
- Todos os registros são lidos e validados **antes** de substituir o conjunto atual.
- **Qualquer** registro inválido → carregamento **rejeitado**; conjunto anterior (se existir) **preservado**.
- Carregamento válido **substitui** o conjunto anterior.
- Erros a tratar: arquivo inexistente, inacessível ou vazio; registro incompleto ou inválido; PID duplicado; PID ≤ 0; nome vazio/incompatível; prioridade fora de 1 a 5; CPU ≤ 0; mais de `MAX_PROCESSOS` registros.
- Sugestão: informar ao usuário o **número da linha** e o motivo do erro.

### 1.3 Gravação

- Nome do arquivo de destino informado pelo usuário.
- Se o arquivo **já existe**, pedir confirmação antes de sobrescrever.
- Grava **apenas dados originais**, na **ordem de carga**, no formato acima.
- **Nunca** grava dados de controle.
- O arquivo gerado deve poder ser recarregado **sem perda ou alteração** (teste de ida e volta).
- Sem processos carregados → erro (nada a gravar).
- Permitida a qualquer momento, inclusive durante ou após a simulação.

## 2. Arquivo de eventos (`eventos.txt`)

Registro cronológico; cada linha traz o **relógio** (e o **PID**, quando aplicável).

### 2.1 Eventos obrigatórios

- Início da simulação e valor do quantum.
- Seleção de processo (com a PD no momento da seleção).
- Término de quantum.
- Retorno à fila de prontos.
- Continuidade da execução quando não há outros prontos.
- Finalização de processo.
- Encerramento da simulação.

### 2.2 Exemplo do enunciado (quantum = 3)

```
[000] Inicio da simulacao. Quantum = 3
[000] Processo 1 selecionado. PD = 51.67
[003] Processo 1 esgotou seu quantum.
[003] Processo 4 selecionado. PD = 47.33
[003] Processo 1 retornou a fila de prontos.
[006] Processo 4 esgotou seu quantum.
[006] Processo 1 selecionado. PD = 58.22
[006] Processo 4 retornou a fila de prontos.
```

O formato pode ser adaptado, desde que permita acompanhar e **verificar** a sequência.

### 2.3 Regras

- Recriado (sobrescrito) a **cada simulação**, sem misturar execuções.
- Falha ao criar/gravar → tratar o erro e informar o usuário.

> **[PREENCHER]** Texto final das mensagens (finalização, continuidade, encerramento): `________________`

## 3. Arquivo de resultados (`relatorio.txt`)

Gerado ao **final** da simulação; só é disponibilizado como relatório final após a conclusão.

### 3.1 Dados por processo

PID e nome · prioridade base · tempo total de CPU · instante da primeira execução · instante de finalização · tempo de espera acumulado · tempo de resposta · tempo de retorno · quanta recebidos.

### 3.2 Dados gerais

Quantidade de processos executados · quantum utilizado · tempo total da simulação · tempo médio de espera · tempo médio de resposta · tempo médio de retorno · total de quanta · ordem de finalização.

Fórmulas em [07 - Métricas](07-metrics.md). Médias com **duas casas decimais**.

### 3.3 Esboço de leiaute (ilustrativo)

```
==================== RELATORIO FINAL ====================
Processos executados : N        Quantum : Q
Tempo total          : T

PID Nome        Prio CPU  1aExec Fim  Espera Resposta Retorno Quanta
 1  Editor       5   12    0     ..    ..      ..       ..      ..
...
Tempo medio de espera   : 0.00
Tempo medio de resposta : 0.00
Tempo medio de retorno  : 0.00
Total de quanta         : 0
Ordem de finalizacao    : P_a, P_b, ...
```

## 4. Organização dos resultados (entregável)

É preciso identificar o **conjunto de processos** e o **quantum** de cada simulação. Como os nomes `eventos.txt` e `relatorio.txt` são regravados, sugere-se **copiar** as saídas após cada execução:

```
resultados/
└── <conjunto>_q<quantum>/
    ├── eventos.txt
    └── relatorio.txt
```

Exemplo: `resultados/processos_exemplo_q3/`.

## 5. Espaço para preenchimento

> **[PREENCHER]** Convenção final de nomes de arquivos de teste e de resultados: `________________`
