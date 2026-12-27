# 04 - Escalonamento

## 1. Quantum

- Inteiro positivo de ciclos, definido pelo usuário **antes** da simulação.
- O processo deixa a CPU quando **conclui** ou **esgota o quantum**.
- Se `tempo_restante < quantum`, o processo termina assim que concluir, **sem consumir** o restante do quantum.
- Se a conclusão coincide com o fim do quantum, o processo é **finalizado** (não volta à fila).

## 2. Prioridade dinâmica (PD)

```txt
PD = 10 × P + 2 × E + 20 / R
```

| Símbolo | Significado                                  | Fonte              |
| ------- | -------------------------------------------- | ------------------ |
| `P`     | Prioridade base (1 a 5)                      | Arquivo de entrada |
| `E`     | Tempo de espera **atual** na fila de prontos | Controle           |
| `R`     | Tempo restante de CPU (> 0)                  | Controle           |

- A divisão `20 / R` usa **aritmética real** (`double`/`float`), nunca divisão inteira.
- Maior PD = maior preferência.
- Aplica-se **somente** a processos prontos com `R > 0` (evita divisão por zero).
- Coeficientes **fixos** (constantes simbólicas).
- `E` é **zerado** ao ser selecionado; `espera_acumulada` **nunca** é zerada durante a simulação.

## 3. Critérios de desempate

Quando a PD é igual, aplicam-se, nesta ordem:

1. **Maior** tempo de espera atual (`E`).
2. **Menor** tempo restante de CPU (`R`).
3. **Menor** ordem de entrada na fila (entrou primeiro).

Devem valer **em qualquer quantidade de ordenações**. Para isso, o Bubble Sort precisa ser estável em relação ao critério 3, ou comparar explicitamente `ordem_entrada_fila`.

Comparação (pseudocódigo), retorna verdadeiro se `a` deve ficar **antes** de `b`:

```txt
precede(a, b):
    se PD(a) != PD(b)       → PD(a) > PD(b)      // ver nota sobre tolerância em 11
    se E(a)  != E(b)        → E(a)  > E(b)
    se R(a)  != R(b)        → R(a)  < R(b)
    retorna ordem(a) < ordem(b)
```

## 4. Regras de escalonamento

| Regra                              | Descrição                                                                                                                                                                       |
| ---------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **1. Inicialização**               | Insere **todos** os processos na fila, na ordem do arquivo. Estado inicial: `R = total`, `E = 0`, acumulado `= 0`, quanta `= 0`, `PRONTO`. Depois, seleciona o primeiro da fila |
| **2. Seleção**                     | Remove **somente** o primeiro elemento da fila                                                                                                                                  |
| **3. Conclusão**                   | `R = 0` → `FINALIZADO`; se houver prontos, seleciona o primeiro da fila                                                                                                         |
| **4. Fim de quantum, com prontos** | Retira o **próximo** da fila **antes** de reinserir o processo que saiu; depois reinsere (recalcula PD e ordena). Impede dois quanta consecutivos havendo concorrência          |
| **5. Fim de quantum, fila vazia**  | Processo continua na CPU com novo quantum; **não** é reinserido                                                                                                                 |
| **6. Contagem de quanta**          | Incrementa a cada intervalo concedido, inclusive em continuidade (Regra 5) e em intervalo encerrado antes pela conclusão                                                        |
| **7. Encerramento**                | Quando todos os processos estiverem finalizados                                                                                                                                 |

## 5. Relógio e ciclo

Relógio virtual inteiro, inicia em **0**. Cada incremento = 1 unidade de tempo. **Antes do primeiro ciclo**, a fila está montada e o primeiro processo já foi selecionado (relógio = 0).

Cada ciclo executa, **nesta ordem**:

| #   | Operação                                                                                               |
| --- | ------------------------------------------------------------------------------------------------------ |
| 1   | Executar 1 unidade de tempo do processo na CPU                                                         |
| 2   | Atualizar `tempo_restante` e `quantum_restante`                                                        |
| 3   | Incrementar `espera_atual` e `espera_acumulada` dos processos que **permaneceram na fila** neste ciclo |
| 4   | Incrementar o relógio                                                                                  |
| 5   | Verificar se o processo concluiu ou esgotou o quantum                                                  |
| 6   | Escalonar, se necessário                                                                               |
| 7   | Verificar se todos terminaram; se sim, encerrar                                                        |

### Pseudocódigo

```txt
iniciar_simulacao():
    reiniciar_controle(); fila_inicializar()
    para cada processo, na ordem do arquivo: fila_inserir(p)
    relogio ← 0; log("Inicio da simulacao. Quantum = q")
    selecionar_proximo()

selecionar_proximo():                  // fila não vazia
    p ← fila_remover_primeiro()
    log("Processo p selecionado. PD = ...")   // PD com o E de antes do reset
    p.espera_atual ← 0
    se p.primeira_execucao == -1: p.primeira_execucao ← relogio
    p.estado ← EM_EXECUCAO; p.quanta++; total_quanta++
    quantum_restante ← quantum; em_execucao ← p

executar_ciclo():
    p ← em_execucao
    p.tempo_restante--; quantum_restante--                    // 1 e 2
    para cada q na fila: q.espera_atual++; q.espera_acumulada++   // 3
    relogio++                                                 // 4
    se p.tempo_restante == 0:                                 // 5 e 6
        finalizar(p)               // estado, instante = relogio, ordem, log
        se !fila_vazia(): selecionar_proximo()
    senão se quantum_restante == 0:
        log("Processo p esgotou seu quantum")
        se fila_vazia():
            quanta++; total_quanta++; quantum_restante ← quantum
            log("Processo p continua na CPU")                 // Regra 5
        senão:
            selecionar_proximo()                              // Regra 4: retira primeiro
            p.estado ← PRONTO; p.espera_atual ← 0
            fila_inserir(p)                                   // recalcula PD e ordena
            log("Processo p retornou a fila de prontos")
    se finalizados == total: encerrar()                       // 7
```

> Atenção: em `selecionar_proximo` na Regra 4, o processo que **saiu** da CPU ainda não está na fila, portanto não é candidato a ser escolhido nesse momento.

## 6. Valores de PD exibidos

A fila **não** é reordenada a cada ciclo (todos os prontos ganham o mesmo `+1` em `E`, preservando a ordem relativa). Porém, **PD mostrada ao usuário ou gravada em arquivo deve refletir o instante atual**: recalcule a PD no momento de exibir/registrar (ex.: ao listar a fila ou ao registrar "selecionado").

## 7. Exemplo de referência (do enunciado) e verificação

Entrada: 5 processos, quantum 3.

| PID | Nome        | P   | CPU |
| --- | ----------- | --- | --- |
| 1   | Editor      | 5   | 12  |
| 2   | Navegador   | 2   | 6   |
| 3   | Terminal    | 1   | 8   |
| 4   | Compilador  | 4   | 15  |
| 5   | Calculadora | 3   | 4   |

PD inicial (todos com `E = 0`): P1 = 51,67 · P4 = 41,33 · P5 = 35,00 · P2 = 23,33 · P3 = 12,50 → ordem da fila: 1, 4, 5, 2, 3.

Trecho de eventos do enunciado e conferência:

| Evento                 | Conta              | Resultado                                             |
| ---------------------- | ------------------ | ----------------------------------------------------- |
| `[000]` P1 selecionado | 10·5 + 2·0 + 20/12 | **51,67**                                             |
| `[003]` P4 selecionado | 10·4 + 2·3 + 20/15 | **47,33** (esperou 3 ciclos)                          |
| `[006]` P1 selecionado | 10·5 + 2·3 + 20/9  | **58,22** (voltou com `E=0`, esperou 3 ciclos, `R=9`) |

Observações importantes que o exemplo confirma:

- A PD registrada na seleção usa o `E` **antes** do reset para 0.
- No instante 3, P4 é selecionado **antes** de P1 retornar à fila (Regra 4); por isso aparece "P4 selecionado" antes de "P1 retornou".
- Tempo total esperado da simulação: 12 + 6 + 8 + 15 + 4 = **45** ciclos.

## 8. Espaço para preenchimento

> **[PREENCHER]** Trace completo da execução deste exemplo gerado pelo programa (ciclo a ciclo): `________________`
> **[PREENCHER]** Observações sobre o efeito do quantum nas métricas: `________________`
