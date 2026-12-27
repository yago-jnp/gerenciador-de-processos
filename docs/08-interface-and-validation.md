# 08 - Interface e Validação

## 1. Menu textual (sugestão do enunciado)

```bash
===================================
 CPU - GERENCIADOR DE PROCESSOS
===================================
1 - Carregar processos de arquivo
2 - Listar processos carregados
3 - Salvar processos em arquivo
4 - Definir quantum
5 - Executar um ciclo da simulacao
6 - Executar simulacao completa
7 - Exibir estado atual do sistema
8 - Exibir relatorio de resultados
9 - Reiniciar simulacao
0 - Encerrar programa
Opcao:
```

A organização pode mudar, desde que todas as funcionalidades existam.

## 2. Opções do menu

| Opção | Comportamento                                                                                 |
| ----- | --------------------------------------------------------------------------------------------- |
| 1     | Pede o nome do arquivo; valida e carrega (ver [06](06-file-handling.md))                      |
| 2     | Mostra apenas dados originais (PID, nome, prioridade, CPU), em qualquer fase                  |
| 3     | Pede nome de destino; confirma sobrescrita; grava dados originais                             |
| 4     | Pede o quantum (inteiro positivo)                                                             |
| 5     | Avança 1 ciclo; na 1ª vez, faz a inicialização (montar fila, selecionar o primeiro)           |
| 6     | Executa até todos finalizarem; continua do estado atual se já iniciada                        |
| 7     | Mostra o estado conforme seção 4                                                              |
| 8     | Mostra o relatório final, apenas com simulação concluída                                      |
| 9     | Restaura dados de controle; preserva os originais; fila reconstruída na próxima inicialização |
| 0     | Encerra o programa                                                                            |

Os modos 5 e 6 usam **as mesmas rotinas** e produzem os **mesmos resultados**.

## 3. Fases da simulação e regras de uso

| Fase           | Quando                                             |
| -------------- | -------------------------------------------------- |
| `SEM_DADOS`    | Nenhum processo carregado                          |
| `PRONTA`       | Processos carregados, simulação ainda não iniciada |
| `EM_ANDAMENTO` | Após a inicialização e antes da conclusão          |
| `CONCLUIDA`    | Todos finalizados                                  |

| Operação             | SEM_DADOS                | PRONTA                     | EM_ANDAMENTO        | CONCLUIDA                        |
| -------------------- | ------------------------ | -------------------------- | ------------------- | -------------------------------- |
| 1 Carregar           | Sim                      | Sim                        | **Não**             | Sim (zera o estado de simulação) |
| 2 Listar             | Erro: sem dados          | Sim                        | Sim                 | Sim                              |
| 3 Salvar             | Erro: sem dados          | Sim                        | Sim                 | Sim                              |
| 4 Definir quantum    | Sim                      | Sim                        | **Não**             | Sim\*                            |
| 5 Ciclo / 6 Completa | Erro: sem dados          | Sim (exige quantum válido) | Sim                 | **Não** (exige reiniciar)        |
| 7 Estado             | Informa que não há dados | Sim                        | Sim                 | Sim                              |
| 8 Relatório          | Erro                     | Erro: não concluída        | Erro: não concluída | Sim                              |
| 9 Reiniciar          | Erro: sem dados          | Sim                        | Sim                 | Sim                              |

\* Decisão a registrar em [11 - Decisões](11-design-decisions.md).

## 4. Exibição do estado atual (opção 7)

Mínimo exigido:

- Instante atual do relógio.
- Valor do quantum.
- Processo em execução (se houver) e seu tempo restante de CPU.
- Ciclos restantes do quantum atual.
- Fila na **ordem de escalonamento**, com **PD** (valor atual), **espera atual** e **tempo restante** de cada pronto.
- Processos finalizados.

## 5. Tratamento de erros (mínimo exigido)

| Situação                                               | Tratamento esperado                                |
| ------------------------------------------------------ | -------------------------------------------------- |
| Arquivo inexistente, inacessível ou vazio              | Mensagem; nada é alterado                          |
| Registro incompleto ou inválido                        | Rejeitar carga inteira; preservar dados anteriores |
| PID duplicado                                          | Rejeitar                                           |
| PID ≤ 0                                                | Rejeitar                                           |
| Nome vazio ou fora do formato                          | Rejeitar                                           |
| Prioridade fora de 1 a 5                               | Rejeitar                                           |
| Tempo de CPU ≤ 0                                       | Rejeitar                                           |
| Mais processos que a capacidade                        | Rejeitar, informando o limite                      |
| Quantum inválido (≤ 0, não numérico)                   | Mensagem; mantém valor anterior                    |
| Iniciar sem processos                                  | Mensagem                                           |
| Iniciar sem quantum válido                             | Mensagem                                           |
| Carregar ou alterar quantum com simulação em andamento | Mensagem de bloqueio                               |
| Remover de fila vazia                                  | Código de erro; sem queda                          |
| Inserir em fila cheia                                  | Código de erro; sem queda                          |
| Salvar sem dados                                       | Mensagem                                           |
| Falha ao criar/gravar arquivos de saída                | Mensagem; dados internos íntegros                  |
| Relatório antes da conclusão                           | Mensagem                                           |
| Opção inválida no menu                                 | Mensagem; volta ao menu                            |

**Princípio:** entrada inválida não encerra o programa e não corrompe dados.

## 6. Boas práticas de entrada

- Ler **linhas** com `fgets` e converter com `strtol`/`sscanf`, validando o resultado (evita laços infinitos com `scanf` em entradas não numéricas).
- Tratar entrada com letras, vazia, negativa ou muito longa.
- Limpar o buffer quando a linha for maior que o buffer.
- Centralizar a leitura segura em funções reutilizáveis (`ler_inteiro`, `ler_texto`, `confirmar`).

## 7. Espaço para preenchimento

> **[PREENCHER]** Capturas de tela do menu, do estado e do relatório: `________________`
> **[PREENCHER]** Mensagens de erro finais adotadas: `________________`
