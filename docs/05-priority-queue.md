# 05 - Fila de Prioridades

## 1. Características obrigatórias

- Implementada em **vetor de tamanho fixo** (capacidade `MAX_PROCESSOS`).
- Permanece **ordenada**: o processo de maior prioridade (considerando desempates) ocupa sempre a **posição 0**.
- **Proibido:** fila circular, lista encadeada, alocação dinâmica.
- **Proibido** buscar sequencialmente o maior PD para escolher o próximo. A seleção é apenas "remover o primeiro".

## 2. Estrutura sugerida

```c
typedef struct {
    int elementos[MAX_PROCESSOS];   // índices em processos[] (ou cópias de Processo)
    int tamanho;
} FilaPrioridade;
```

Posições `0` a `tamanho-1` são válidas; a posição 0 é a frente.

## 3. Operações obrigatórias

| Operação           | Função sugerida           | Comportamento                                      | Erro a tratar |
| ------------------ | ------------------------- | -------------------------------------------------- | ------------- |
| Inicializar        | `fila_inicializar`        | `tamanho = 0`                                      | n/a           |
| Vazia?             | `fila_vazia`              | `tamanho == 0`                                     | n/a           |
| Cheia?             | `fila_cheia`              | `tamanho == MAX_PROCESSOS`                         | n/a           |
| Inserir            | `fila_inserir`            | Ver seção 4                                        | Fila cheia    |
| Remover primeiro   | `fila_remover_primeiro`   | Ver seção 5                                        | Fila vazia    |
| Consultar primeiro | `fila_consultar_primeiro` | Retorna a posição 0 sem remover                    | Fila vazia    |
| Exibir             | `fila_exibir`             | Lista na ordem de escalonamento, com PD atualizada | n/a           |

Operações de erro devem **retornar código de status** (não abortar o programa).

## 4. Inserção

Sempre, nesta ordem:

1. Inserir o processo na **última** posição.
2. **Recalcular** a PD de **todos** os processos da fila.
3. **Ordenar** a fila (Bubble Sort).

O recálculo e a ordenação fazem **parte** da operação de inserção (não ficam fora dela).

Inserções ocorrem (a) na inicialização, para cada processo do arquivo, e (b) quando um processo volta da CPU após esgotar o quantum.

Ao inserir, definir `espera_atual` conforme a regra (0 na reinserção) e atribuir `ordem_entrada_fila` crescente.

## 5. Remoção

- Somente pelo **início**.
- Após remover, **deslocar** os elementos restantes uma posição para a esquerda e decrementar `tamanho`.

```txt
remover_primeiro():
    se vazia: erro
    r ← elementos[0]
    para i de 0 até tamanho-2: elementos[i] ← elementos[i+1]
    tamanho--
    retorna r
```

## 6. Ordenação: Bubble Sort

- Algoritmo obrigatório; usa a função de comparação de [04 - Escalonamento](04-scheduling.md#3-critérios-de-desempate).
- Ordem **decrescente** de prioridade: o "maior" vai para o início.
- Troca apenas quando o par está **estritamente fora de ordem**, o que mantém a estabilidade.

```txt
bubble_sort(fila):
    para i de 0 até tamanho-2:
        trocou ← falso
        para j de 0 até tamanho-2-i:
            se precede(fila[j+1], fila[j]):
                trocar(fila[j], fila[j+1]); trocou ← verdadeiro
        se !trocou: interromper
```

- A fila **não** é reordenada a cada ciclo; apenas nas inserções (ver [04, seção 6](04-scheduling.md#6-valores-de-pd-exibidos)).
- Complexidade: O(n²) por ordenação, com n ≤ 100, o que é aceitável.

## 6.1 Por que a ordem relativa se mantém entre inserções

Durante os ciclos, todos os processos prontos recebem o mesmo incremento em `E`. A PD de todos sobe de modo igual (`+2` por ciclo), e `P` e `R` não mudam enquanto aguardam. Logo, a ordem entre eles não se altera até a próxima inserção.

## 7. Invariantes para testes

- [ ] Após qualquer inserção, a fila está ordenada segundo `precede`.
- [ ] A posição 0 é sempre o processo escolhido pelo escalonador.
- [ ] `0 ≤ tamanho ≤ MAX_PROCESSOS`.
- [ ] Nenhum processo `FINALIZADO` ou `EM_EXECUCAO` está na fila.
- [ ] Nenhum processo aparece duas vezes.

## 8. Espaço para preenchimento

> **[PREENCHER]** Assinaturas finais das funções da fila: `________________`
> **[PREENCHER]** Análise de complexidade / observações: `________________`
