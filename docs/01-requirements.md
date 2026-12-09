# 01 - Requisitos

Consolida o que o enunciado exige, sem repetições. Os demais documentos detalham cada item.

## 1. Visão geral

Simulador de escalonamento de processos em CPU de núcleo único, em C, com **Round Robin modificado** e **fila de prioridades dinâmicas**. A execução é simulada em **ciclos** (unidades discretas de tempo) controlados por um relógio virtual. Não se usam funções de temporização real.

## 2. Escopo

**Considerado:** um núcleo; todos os processos disponíveis desde o instante 0; uma única fila de prioridades.

**Não considerado:** E/S, bloqueios, interrupções externas, paralelismo, custo de troca de contexto, processos reais do SO.

## 3. Requisitos funcionais

| ID   | Requisito                           | Detalhes                                                                                                                                                                   |
| ---- | ----------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| RF01 | Carregar processos de arquivo-texto | Nome do arquivo informado pelo usuário; valida todos os registros; substitui o conjunto anterior; se houver registro inválido, rejeita tudo e preserva o conjunto anterior |
| RF02 | Listar processos carregados         | Apenas dados originais; disponível em qualquer estado da simulação                                                                                                         |
| RF03 | Salvar processos em arquivo         | Apenas dados originais, na ordem de carga; nome informado pelo usuário; confirmação antes de sobrescrever; formato relido pelo próprio sistema sem perdas                  |
| RF04 | Definir quantum                     | Inteiro positivo; bloqueado durante simulação em andamento                                                                                                                 |
| RF05 | Executar um ciclo                   | Na primeira chamada faz a inicialização                                                                                                                                    |
| RF06 | Executar simulação completa         | Continua do estado atual; mesmo resultado do passo a passo                                                                                                                 |
| RF07 | Exibir estado atual                 | Relógio, quantum, processo em execução, restante de CPU, ciclos restantes do quantum, fila ordenada (PD, E, R), finalizados                                                |
| RF08 | Exibir relatório                    | Somente após a conclusão                                                                                                                                                   |
| RF09 | Reiniciar simulação                 | Restaura dados de controle, preserva dados originais; fila reconstruída na próxima inicialização                                                                           |
| RF10 | Gerar `eventos.txt`                 | Log cronológico com relógio e PID                                                                                                                                          |
| RF11 | Gerar `relatorio.txt`               | Métricas individuais e gerais                                                                                                                                              |
| RF12 | Menu textual                        | Todas as funcionalidades acessíveis                                                                                                                                        |

**Não haverá** inclusão, alteração ou exclusão individual de processos pela interface.

## 3.1 Regras gerais de uso

- A simulação só inicia com processos carregados **e** quantum válido.
- Não se pode carregar outro conjunto nem alterar o quantum com simulação em andamento.
- Listar e salvar processos é permitido a qualquer momento.
- Após a conclusão, nova execução exige reinicialização ou novo carregamento.
- Eventos e relatório são regerados a cada simulação, sem misturar execuções.

## 4. Requisitos não funcionais e restrições de implementação

| Recurso                                                   | Condição     |
| --------------------------------------------------------- | ------------ |
| Linguagem C                                               | Obrigatório  |
| Vetores de tamanho fixo                                   | Obrigatório  |
| `struct`                                                  | Obrigatório  |
| Funções e procedimentos                                   | Obrigatório  |
| Fila de prioridades                                       | Obrigatório  |
| Bubble Sort                                               | Obrigatório  |
| Arquivos-texto                                            | Obrigatório  |
| Modularização                                             | Obrigatório  |
| Constantes simbólicas                                     | Obrigatório  |
| Ponteiros                                                 | Permitido    |
| Alocação dinâmica (`malloc`, `calloc`, `realloc`, `free`) | **Proibido** |
| Filas circulares                                          | **Proibido** |
| Listas encadeadas                                         | **Proibido** |
| Threads e processos reais                                 | **Proibido** |
| Bibliotecas externas de estruturas de dados               | **Proibido** |
| Interface gráfica                                         | Não exigido  |

- Capacidade mínima de **100 processos**, definida por **constante simbólica** (alterável em um único ponto).
- Código indentado, com nomes significativos e boas práticas.
- Entrada inválida **nunca** deve encerrar o programa de forma inesperada nem corromper dados.

## 5. Critérios de aceitação gerais

- [ ] Todas as funcionalidades RF01 a RF12 operantes.
- [ ] Nenhuma função proibida utilizada (verificar com `grep`, ver [10 - Desenvolvimento](10-development.md)).
- [ ] Passo a passo e execução completa produzem resultados idênticos.
- [ ] Invariantes de métricas verificados (ver [07 - Métricas](07-metrics.md)).
- [ ] Todos os cenários de [09 - Plano de testes](09-test-plan.md) executados.

## 6. Espaço para preenchimento

> **[PREENCHER]** Requisitos adicionais assumidos pela equipe (extras além do enunciado): `________________`
