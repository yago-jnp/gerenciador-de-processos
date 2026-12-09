# 07 - Métricas de Desempenho

Todos os tempos são em **ciclos** do relógio virtual. O início da simulação é o instante 0.

## 1. Métricas por processo

| Métrica                             | Definição                                  | Fórmula                                                                                |
| ----------------------------------- | ------------------------------------------ | -------------------------------------------------------------------------------------- |
| **Tempo de espera**                 | Total de ciclos na fila de prontos         | `instante_finalizacao − tempo_total_cpu` (deve coincidir com o acumulado por contagem) |
| **Tempo de resposta**               | Do início da simulação à primeira execução | `instante_primeira_execucao`                                                           |
| **Tempo de retorno** (_turnaround_) | Do início da simulação à finalização       | `instante_finalizacao`                                                                 |
| **Quanta recebidos**                | Intervalos concedidos                      | Contador (inclui continuidades e intervalo encerrado por conclusão)                    |

## 2. Métricas gerais

| Métrica                  | Fórmula                                       |
| ------------------------ | --------------------------------------------- |
| Processos executados     | Quantidade de processos finalizados           |
| Tempo médio de espera    | `Σ espera / N`                                |
| Tempo médio de resposta  | `Σ resposta / N`                              |
| Tempo médio de retorno   | `Σ retorno / N`                               |
| Tempo total da simulação | Valor do relógio no encerramento              |
| Total de quanta          | `Σ quanta` de todos os processos              |
| Ordem de finalização     | Sequência de PIDs, na ordem em que terminaram |

Médias exibidas com **duas casas decimais** (ex.: `%.2f`), calculadas com aritmética real.

## 3. Invariantes de corretude

As métricas servem também para **verificar o sistema**. Devem valer sempre:

| #   | Invariante                                                                                                                             | Motivo                                        |
| --- | -------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------- |
| I1  | Tempo total da simulação = `Σ tempo_total_cpu`                                                                                         | CPU nunca fica ociosa, sem custo de troca     |
| I2  | Para cada processo: `espera_acumulada = finalização − tempo_total_cpu`                                                                 | Definição de espera                           |
| I3  | Retorno = espera + `tempo_total_cpu`                                                                                                   | Consequência de I2                            |
| I4  | `resposta ≤ espera`                                                                                                                    | Todo o tempo antes da 1ª execução é espera    |
| I5  | `quanta ≥ ceil(tempo_total_cpu / quantum)`                                                                                             | Cada quantum cobre no máximo `quantum` ciclos |
| I6  | Se há mais de um processo e o quantum não é suficiente, nenhum processo recebe dois quanta consecutivos enquanto houver outros prontos | Regra 4                                       |
| I7  | Ordem de finalização contém cada PID exatamente uma vez                                                                                | Consistência                                  |
| I8  | Σ dos intervalos executados = Σ tempo total de CPU                                                                                     | Conservação de trabalho                       |

> Implementar uma função de **autoverificação** (opcional, ver [10 - Desenvolvimento](10-development.md)) que confira I1, I2, I3, I5 e I7 ao final de cada simulação.

## 4. Espaço para preenchimento

> **[PREENCHER]** Tabela comparando métricas médias para diferentes quanta (ex.: 1, 2, 3, 5, 10) no mesmo conjunto de processos:

| Conjunto        | Quantum | Espera média | Resposta média | Retorno médio | Total de quanta |
| --------------- | ------- | ------------ | -------------- | ------------- | --------------- |
| **[PREENCHER]** |         |              |                |               |                 |
|                 |         |              |                |               |                 |

> **[PREENCHER]** Análise e conclusões sobre o efeito do quantum: `________________`
