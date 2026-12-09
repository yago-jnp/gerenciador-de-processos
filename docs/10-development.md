# 10 - Desenvolvimento, Entregáveis e Acompanhamento

## 1. Etapas

O projeto é incremental. As etapas 1 a 3 **não podem depender** da fila definitiva (usar seleção provisória atrás de uma interface única; ver [02, seção 4](02-architecture.md#4-desenvolvimento-incremental-etapas-1-a-3-sem-a-fila)).

| Etapa                          | Foco                 | Entregas                                                                                                                     |
| ------------------------------ | -------------------- | ---------------------------------------------------------------------------------------------------------------------------- |
| **1** Modelagem e arquivos     | Dados e E/S          | Estruturas; leitura e validação; listagem; gravação; testes de leitura/escrita                                               |
| **2** Simulação da CPU         | Núcleo da simulação  | Relógio virtual; estados; controle do quantum; atualização de execução e espera; finalização; modos passo a passo e completo |
| **3** Prioridades e resultados | Regras e saídas      | Cálculo da PD; comparação e desempate; Bubble Sort; regras de escalonamento; eventos; métricas; relatórios                   |
| **4** Fila e integração        | Estrutura definitiva | Armazenamento da fila; operações obrigatórias; PD e ordenação na inserção; integração ao escalonador; testes finais          |

### Checklist por etapa

**Etapa 1**

- [ ] `struct` de processo e constantes simbólicas
- [ ] Leitura com todas as validações
- [ ] Carga atômica (inválido = rejeita tudo, preserva anterior)
- [ ] Listagem
- [ ] Gravação com confirmação de sobrescrita
- [ ] Ida e volta (carregar → salvar → recarregar) sem perdas

**Etapa 2**

- [ ] Relógio e ciclo na ordem dos 7 passos
- [ ] Estados e transições corretos
- [ ] Quantum e finalização antecipada
- [ ] Espera atual/acumulada
- [ ] Passo a passo = completa

**Etapa 3**

- [ ] PD em `double`
- [ ] Comparação com 3 critérios de desempate
- [ ] Bubble Sort
- [ ] Regras 1 a 7
- [ ] `eventos.txt` e `relatorio.txt`
- [ ] Métricas e invariantes

**Etapa 4**

- [ ] Fila em vetor fixo com 7 operações
- [ ] PD recalculada e fila ordenada **dentro** da inserção
- [ ] Seleção exclusivamente por `fila_remover_primeiro`
- [ ] Código provisório removido
- [ ] Todos os testes executados

## 2. Verificações de conformidade com as restrições

Executar antes da entrega, na raiz do repositório:

```bash
# Nenhuma alocação dinâmica (esperado: sem resultados)
grep -nE "\b(malloc|calloc|realloc|free)\b" src/*.c src/*.h

# Nenhuma thread / processo real (esperado: sem resultados)
grep -nE "pthread|fork\(|<threads.h>" src/*.c src/*.h

# Nenhuma temporização real (esperado: sem resultados)
grep -nE "sleep|usleep|clock\(|time\(" src/*.c src/*.h

# Compilação sem avisos
gcc -std=c99 -Wall -Wextra -pedantic -o simulador src/*.c
```

Verificação manual: nenhuma lista encadeada, nenhuma fila circular, constante `MAX_PROCESSOS` usada em todos os limites.

## 3. Entregáveis

| Item                   | Conteúdo                                                                                        | Local sugerido    |
| ---------------------- | ----------------------------------------------------------------------------------------------- | ----------------- |
| Código-fonte           | Todos os arquivos necessários à compilação e execução, organizados e identificados              | `src/`            |
| Arquivos de teste      | Conjuntos de processos usados na validação e na análise                                         | `tests/entradas/` |
| Arquivos de resultados | `eventos.txt` e `relatorio.txt` das simulações analisadas, identificando o conjunto e o quantum | `resultados/`     |
| Documentação           | README e `docs/`                                                                                | raiz e `docs/`    |

Checklist de entrega:

- [ ] Compila em máquina limpa seguindo o README.
- [ ] Todos os arquivos de teste presentes.
- [ ] Resultados identificados por conjunto e quantum.
- [ ] Casos de teste com entrada, esperado, obtido e status preenchidos.
- [ ] Campos **[PREENCHER]** resolvidos em todos os documentos.
- [ ] LICENSE com ano e autores.

## 4. Avaliação

O enunciado informa que o projeto é avaliado em aspectos teóricos e práticos, conforme os objetivos das duas disciplinas.

> **[PREENCHER]** Critérios, pesos e datas informados pelo professor: `________________`

## 5. Cronograma e responsabilidades

| Etapa         | Responsável     | Início | Prazo | Status |
| ------------- | --------------- | ------ | ----- | ------ |
| 1             | **[PREENCHER]** |        |       | ☐      |
| 2             |                 |        |       | ☐      |
| 3             |                 |        |       | ☐      |
| 4             |                 |        |       | ☐      |
| Testes finais |                 |        |       | ☐      |
| Entrega       |                 |        |       | ☐      |

## 6. Registro de problemas e aprendizados

| Data            | Problema | Solução | Responsável |
| --------------- | -------- | ------- | ----------- |
| **[PREENCHER]** |          |         |             |

## 7. Referências

> **[PREENCHER]** Material das disciplinas, livros e links consultados (ex.: Tanenbaum, _Sistemas Operacionais Modernos_, capítulo sobre escalonamento): `________________`
