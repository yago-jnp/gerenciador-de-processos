# 11 - Decisões de Projeto e Pontos de Atenção

O enunciado deixa alguns detalhes em aberto. Esta página registra as **interpretações adotadas**. Revise cada linha com a equipe (e com o professor, quando houver dúvida) e preencha a coluna de decisão.

## 1. Pontos ambíguos e decisão proposta

| #   | Ponto                                             | Proposta                                                                                                                                                                                            | Decisão final |
| --- | ------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------- |
| D1  | Quando a simulação passa a "em andamento"         | Após a inicialização (primeiro ciclo executado ou opção 6). Antes disso, ainda é possível carregar/alterar quantum                                                                                  | [PREENCHER]   |
| D2  | Primeiro processo selecionado                     | É o **primeiro da fila já ordenada por PD**, não o primeiro registro do arquivo (o exemplo do enunciado confirma). A ordem do arquivo só define a ordem de inserção e, portanto, o último desempate | [PREENCHER]   |
| D3  | PD registrada em "selecionado"                    | Calculada com o `E` **antes** do reset (confere com o exemplo: 47,33 e 58,22)                                                                                                                       | [PREENCHER]   |
| D4  | Comparação de `double`                            | Comparar PD com tolerância (ex.: `1e-9`, constante simbólica) para que empates reais caiam nos critérios de desempate, evitando falhas de arredondamento                                            | [PREENCHER]   |
| D5  | Terceiro desempate ("ordem de entrada na fila")   | Contador crescente atribuído a **cada inserção**, inclusive reinserções                                                                                                                             | [PREENCHER]   |
| D6  | `E` de processo reinserido                        | `0` na reinserção; não acumula espera no ciclo em que voltou à fila (a espera conta a partir do ciclo seguinte)                                                                                     | [PREENCHER]   |
| D7  | Contabilizar quantum                              | Incrementa na **seleção** (início do intervalo) e na **continuidade** (Regra 5)                                                                                                                     | [PREENCHER]   |
| D8  | Fila guarda índices ou cópias                     | Índices do vetor de processos (evita cópias dessincronizadas)                                                                                                                                       | [PREENCHER]   |
| D9  | Registro com campos extras ou linhas em branco    | Linha com campos faltando **ou sobrando** = inválida. Linhas totalmente em branco: **[decidir]** ignorar ou rejeitar                                                                                | [PREENCHER]   |
| D10 | Tamanho máximo do nome                            | Definir `TAM_NOME`; nome maior que o limite = inválido (não truncar silenciosamente)                                                                                                                | [PREENCHER]   |
| D11 | PID/prioridade/CPU não numéricos ou fora de `int` | Inválido (usar `strtol` com verificação)                                                                                                                                                            | [PREENCHER]   |
| D12 | Alterar quantum na fase `CONCLUIDA`               | Permitido (só é bloqueado em andamento); nova execução exige reiniciar                                                                                                                              | [PREENCHER]   |
| D13 | Reiniciar durante simulação em andamento          | Permitido (aborta a simulação atual e restaura o controle)                                                                                                                                          | [PREENCHER]   |
| D14 | Carregar arquivo após conclusão                   | Permitido; descarta o estado da simulação anterior                                                                                                                                                  | [PREENCHER]   |
| D15 | `relatorio.txt` de execução anterior              | Ao iniciar nova simulação, truncar/remover os arquivos de saída antigos, para que o relatório final só exista após a conclusão correspondente                                                       | [PREENCHER]   |
| D16 | Codificação das saídas                            | ASCII sem acentos nos arquivos gerados (como no exemplo do enunciado), para evitar problemas de codificação                                                                                         | [PREENCHER]   |
| D17 | Confirmação de sobrescrita                        | Resposta `s`/`S` confirma; qualquer outra cancela                                                                                                                                                   | [PREENCHER]   |
| D18 | Sobrescrita do arquivo de processos carregado     | Permitida com confirmação (inclusive o próprio arquivo de origem)                                                                                                                                   | [PREENCHER]   |

## 2. Armadilhas comuns

- **Divisão inteira** em `20 / R`: use `20.0 / R`.
- **Ordem da Regra 4:** retirar o próximo **antes** de reinserir quem saiu; do contrário o mesmo processo pode ser escolhido de novo.
- **Conclusão = fim de quantum:** finalizar, **não** reinserir.
- **Atualizar `E` do processo que está na CPU:** só quem está na fila acumula espera.
- **Reordenar a cada ciclo:** desnecessário; mas **exibir** PD atualizada.
- **Busca linear pelo maior PD:** proibida como forma de seleção.
- **`scanf("%d")` sem validar:** causa laço infinito com letras.
- **Esquecer de resetar o controle ao reiniciar** (principalmente `instante_primeira_execucao = -1`, contadores e `ordem_entrada_fila`).
- **Gravar dados de controle no arquivo de processos.**
- **Fila cheia no reinsert:** com capacidade = `MAX_PROCESSOS`, nunca deve ocorrer (no máximo N−1 prontos além do que está na CPU), mas trate o erro mesmo assim.

## 3. Ideias de extensão (opcionais, após o essencial)

- Autoverificação dos invariantes de [07 - Métricas](07-metrics.md) ao final de cada simulação.
- Diagrama de Gantt em texto (linha do tempo por processo) no relatório.
- Modo comparativo: rodar o mesmo conjunto com vários quanta e tabular médias.
- `Makefile` com alvos `all`, `clean`, `test`.
- Script de testes automatizados (comparar saídas com gabaritos em `tests/esperados/`).
- Geração automática de arquivos de teste (ex.: 100 e 101 processos).

> **[PREENCHER]** Extensões efetivamente implementadas: `________________`

## 4. Registro de dúvidas para o professor

| Data            | Dúvida | Resposta |
| --------------- | ------ | -------- |
| **[PREENCHER]** |        |          |
