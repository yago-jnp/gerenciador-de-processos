# 09 - Plano de Testes

Cada caso deve apresentar: **entrada**, **comportamento esperado**, **resultado obtido** e **sucesso/falha**. Um mesmo caso pode cobrir vários cenários.

## 1. Como registrar

Modelo por caso (copie para cada teste):

| Campo      | Conteúdo                               |
| ---------- | -------------------------------------- |
| ID         | `T__`                                  |
| Cenário(s) |                                        |
| Entrada    | arquivo `tests/entradas/...` + quantum |
| Esperado   |                                        |
| Obtido     | **[PREENCHER]**                        |
| Resultado  | ☐ Sucesso ☐ Falha                      |
| Evidência  | `resultados/<conjunto>_q<N>/`          |

## 2. Matriz de cenários obrigatórios

| ID  | Cenário                                | Comportamento a verificar                   | Entrada / valores esperados                                                                                             | Obtido      | Status |
| --- | -------------------------------------- | ------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- | ----------- | ------ |
| T01 | Arquivo inexistente                    | Erro tratado, sem queda                     | Nome inexistente                                                                                                        | [PREENCHER] | ☐      |
| T02 | Arquivo vazio                          | Erro tratado                                | `vazio.txt` (0 bytes)                                                                                                   | [PREENCHER] | ☐      |
| T03 | Arquivo com 100 processos              | Capacidade máxima usada                     | 100 linhas válidas                                                                                                      | [PREENCHER] | ☐      |
| T04 | Arquivo com mais de 100 processos      | Carga rejeitada; limite informado           | 101 linhas; dados anteriores preservados                                                                                | [PREENCHER] | ☐      |
| T05 | Carregar, gravar e recarregar          | Dados e formato preservados                 | Comparar arquivos (`diff`)                                                                                              | [PREENCHER] | ☐      |
| T06 | Gravar após simulação                  | Só dados originais gravados                 | Arquivo igual ao da carga                                                                                               | [PREENCHER] | ☐      |
| T07 | Registros inválidos                    | Rejeição + preservação                      | PID duplicado, PID ≤ 0, prio 0 e 6, CPU ≤ 0, linha incompleta, nome ausente (um arquivo por erro)                       | [PREENCHER] | ☐      |
| T08 | Apenas um processo                     | Continua na CPU com fila vazia              | Ver C1                                                                                                                  | [PREENCHER] | ☐      |
| T09 | Dois processos, prioridades diferentes | Seleção e alternância                       | Ver C2                                                                                                                  | [PREENCHER] | ☐      |
| T10 | Prioridades e tempos iguais            | Desempate                                   | Ver C3                                                                                                                  | [PREENCHER] | ☐      |
| T11 | CPU < quantum                          | Finalização antecipada                      | Ver C4                                                                                                                  | [PREENCHER] | ☐      |
| T12 | CPU = quantum                          | Finaliza sem voltar à fila                  | Ver C5                                                                                                                  | [PREENCHER] | ☐      |
| T13 | Quantum = 1                            | Escalonamento a cada ciclo com concorrência | Ver C3                                                                                                                  | [PREENCHER] | ☐      |
| T14 | Quantum > CPU de todos                 | Nenhum retorno à fila                       | Ver C4                                                                                                                  | [PREENCHER] | ☐      |
| T15 | Baixa prioridade com longa espera      | Espera eleva PD                             | [PREENCHER]                                                                                                             | [PREENCHER] | ☐      |
| T16 | Pouco tempo restante                   | `20/R` eleva PD                             | [PREENCHER]                                                                                                             | [PREENCHER] | ☐      |
| T17 | Mantém maior prioridade após quantum   | Sem execução consecutiva                    | Ver C2 (A segue com maior PD)                                                                                           | [PREENCHER] | ☐      |
| T18 | Inserções e remoções sucessivas        | Fila sempre ordenada                        | Teste da fila (seção 4)                                                                                                 | [PREENCHER] | ☐      |
| T19 | Reinicializar                          | Controle restaurado                         | Rodar, reiniciar, rodar de novo: resultados idênticos                                                                   | [PREENCHER] | ☐      |
| T20 | Passo a passo × completa               | Resultados idênticos                        | Mesmo conjunto/quantum; comparar relatórios                                                                             | [PREENCHER] | ☐      |
| T21 | Passo a passo → completa               | Continuidade sem perda                      | Executar _n_ ciclos e depois opção 6                                                                                    | [PREENCHER] | ☐      |
| T22 | Menu / quantum inválidos               | Sem queda                                   | Letras, vazio, 0, negativo                                                                                              | [PREENCHER] | ☐      |
| T23 | Operações bloqueadas                   | Mensagens corretas                          | Carregar/quantum em andamento; relatório antes do fim; iniciar sem dados/quantum                                        | [PREENCHER] | ☐      |
| T24 | Exemplo do enunciado                   | Reproduz o trecho de eventos                | 5 processos, q = 3 (ver [04, seção 7](04-scheduling.md#7-exemplo-de-referência-do-enunciado-e-verificação)); total = 45 | [PREENCHER] | ☐      |

## 3. Casos calculados manualmente

Valores esperados derivados das regras do enunciado. **Confira** cada um antes de usá-lo como gabarito.

### C1: um processo (T08)

`1 Solo 3 5`, quantum **2**.
Seleção em 0; em 2 e 4 esgota quantum com fila vazia (continua); finaliza em 5.
Quanta = **3** · espera = 0 · resposta = 0 · retorno = 5 · tempo total = 5. Médias: 0,00 / 0,00 / 5,00.

### C2: dois processos, prioridades diferentes (T09, T17)

```txt
1 A 5 4
2 B 1 4
```

Quantum **2**.

| Instante | Evento esperado                                         |
| -------- | ------------------------------------------------------- |
| 0        | A selecionado (PD = 55,00)                              |
| 2        | A esgota quantum; B selecionado (PD = 19,00); A retorna |
| 4        | B esgota quantum; A selecionado (PD = 64,00); B retorna |
| 6        | A finaliza; B selecionado (PD = 24,00)                  |
| 8        | B finaliza; fim                                         |

| PID   | Primeira exec. | Fim | Espera | Resposta | Retorno | Quanta |
| ----- | -------------- | --- | ------ | -------- | ------- | ------ |
| A (1) | 0              | 6   | 2      | 0        | 6       | 2      |
| B (2) | 2              | 8   | 4      | 2        | 8       | 2      |

Totais: tempo = **8** · quanta = **4** · médias: espera **3,00**, resposta **1,00**, retorno **7,00** · ordem de finalização: 1, 2.
Note que A mantém a maior PD, mas **não** recebe dois quanta seguidos (B é selecionado em 2).

### C3: iguais, quantum 1 (T10, T13)

```txt
1 X 3 2
2 Y 3 2
```

Quantum **1**. Empate total na carga: vale a ordem de entrada (X primeiro).

| Instante | Evento esperado                                         |
| -------- | ------------------------------------------------------- |
| 0        | X selecionado (PD = 40,00)                              |
| 1        | X esgota quantum; Y selecionado (PD = 42,00); X retorna |
| 2        | Y esgota quantum; X selecionado (PD = 52,00); Y retorna |
| 3        | X finaliza; Y selecionado (PD = 52,00)                  |
| 4        | Y finaliza; fim                                         |

Espera: X = 1, Y = 2 · resposta: X = 0, Y = 1 · retorno: 3 e 4 · quanta: 2 e 2 (total 4) · médias: espera **1,50**, resposta **0,50**, retorno **3,50**.

### C4: CPU menor que o quantum (T11, T14)

```txt
1 A 5 2
2 B 1 3
```

Quantum **5**. A finaliza em 2; B é selecionado em 2 e finaliza em 5. **Nenhum** retorno à fila.
Quanta: 1 e 1 · espera: 0 e 2 · resposta: 0 e 2 · retorno: 2 e 5 · médias **1,00 / 1,00 / 3,50**.

### C5: CPU igual ao quantum (T12)

```txt
1 A 5 3
2 B 1 3
```

Quantum **3**. A finaliza em 3 (sem voltar à fila); B finaliza em 6.
Quanta: 1 e 1 · espera: 0 e 3 · retorno: 3 e 6 · médias: espera **1,50**, resposta **1,50**, retorno **4,50**.

## 4. Testes específicos da fila (T18)

Testes unitários sobre o módulo `fila`, independentes da simulação:

- [ ] Remover de fila vazia retorna erro.
- [ ] Inserir em fila cheia (`MAX_PROCESSOS`) retorna erro.
- [ ] Inserir elementos em ordens variadas: a posição 0 é sempre a de maior prioridade.
- [ ] Desempate **por critério**: construir pares com PD igual e verificar `E` maior primeiro; depois `R` menor primeiro; depois ordem de entrada.
- [ ] Alternar inserções e remoções (ex.: 10 inserções, 3 remoções, 5 inserções): fila sempre ordenada, sem duplicatas.
- [ ] Após remoção, elementos deslocados corretamente.

## 5. Verificação automática dos invariantes

Para toda simulação, conferir [07 - Métricas, seção 3](07-metrics.md#3-invariantes-de-corretude) (I1 a I8).

## 6. Resumo dos resultados

| Total de casos      | Sucesso         | Falha           | Pendente        |
| ------------------- | --------------- | --------------- | --------------- |
| 24 + testes da fila | **[PREENCHER]** | **[PREENCHER]** | **[PREENCHER]** |

> **[PREENCHER]** Falhas encontradas, correções e reteste: `________________`
