# Fechando o Campeonato

Trabalho de Programação — IFES Campus Serra (Coordenadoria de Informática), Prof. Thiago M. Paixão.

**Integrante(s):** RAFAELA GUEDES DE SOUZA - 20252BSI0356 | MARIA CAITANA PASCOAL BANHOS 20252BSI0062

O programa lê os times (`times.csv`) e as partidas (`partidas.csv`) do Campeonato Computacional de
Futebol, apura as estatísticas de cada time, monta a classificação e imprime a tabela e o resumo do
campeonato. A tabela também é gravada em `classificacao.csv`. Não há menu nem interação.

## Como executar

Requisitos: Linux (testado com GCC e `make`).

```bash
make            # compila e executa
make compile    # só compila (gera ./campeonato)
make run        # executa
make clean      # remove objetos, executável e classificacao.csv
```

`times.csv` e `partidas.csv` devem estar na **mesma pasta** de onde o programa é executado. Para
testar outro cenário, copie o arquivo correspondente para `partidas.csv`
(`partidas_vazio.csv`, `partidas_parcial.csv` ou `partidas_completo.csv`).

## Estrutura do repositório

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Orquestra as quatro etapas: carga, apuração, classificação e relatório; libera a memória |
| `team.h/.c` | TAD `Team` |
| `teamlist.h/.c` | TAD `TeamList` (lista duplamente encadeada de times) |
| `match.h/.c` | TAD `Match` |
| `matchlist.h/.c` | TAD `MatchList` (lista encadeada de partidas) |
| `loader.h/.c` | Leitura dos dois arquivos CSV |
| `standings.h/.c` | Apuração das partidas e ordenação da classificação |
| `report.h/.c` | Tabela na tela, `classificacao.csv` e resumo |
| `Makefile` | Compilação (gera `campeonato`) |
| `times.csv`, `partidas.csv` | Dados de entrada |

## Principais TADs

Todos são tipos opacos: a `struct` é definida só no `.c` e acessada apenas pelas funções do `.h`.

- **Team**: id, nome (cópia alocada) e as 5 estatísticas (V, E, D, GM, GS). Saldo de gols e pontos
  **não são armazenados**: `team_goal_diff` e `team_points` calculam na hora. `team_register_match`
  atualiza as estatísticas de um time a partir do resultado de uma partida.
- **TeamList**: lista duplamente encadeada com ponteiros para o primeiro e o último nó (`tl_append`
  em O(1); `tl_get` começa pela ponta mais próxima do índice). Oferece também `tl_insert_sorted`
  (inserção ordenada com função de comparação) e `tl_find_by_id`.
- **Match**: id, os dois IDs de time e os gols de cada lado.
- **MatchList**: lista simplesmente encadeada, com ponteiro para o último nó para manter a ordem do
  arquivo com inserção em O(1).

## Principais decisões de implementação

- **Classificação por inserção ordenada**: `rank_teams` percorre os times apurados e os insere, um a
  um, numa nova `TeamList` já ordenada, sem algoritmo de ordenação à parte. A função de comparação
  aplica os critérios em cascata: PG, vitórias, saldo, gols marcados e menor ID. A inserção para no
  primeiro nó que deve vir *depois* do novo time (comparação estrita), então empates ficam na ordem
  de inserção.
- **Sem free duplo**: a lista da classificação guarda os **mesmos ponteiros** da lista original. Só a
  original é dona dos times (`tl_free`); a da classificação é liberada com `tl_free_keep_teams`, que
  libera os nós mas não os times.
- **Desempates do resumo**: melhor ataque e melhor defesa percorrem a lista já classificada e só
  trocam o escolhido com comparação estrita, então o empate fica com o time mais bem colocado. A
  maior goleada também usa comparação estrita, então vale a primeira partida do arquivo.
- **Campeão ou líder**: o total de partidas é `n(n-1)/2` (todos contra todos, uma vez). "Campeão"
  só aparece quando as partidas lidas igualam esse total; antes disso, "Líder". Sem partidas, o
  resumo traz só a contagem e um aviso.
- **Alinhamento com acentos**: `%-15s` conta bytes, e "õ" ocupa 2 bytes em UTF-8. `report.c` calcula a
  largura visual descontando os bytes de continuação (`10xxxxxx`) e completa com espaços.
- **Leitura dos CSV**: a primeira linha (cabeçalho) é descartada; linhas em branco e malformadas
  são ignoradas; `\r\n` do Windows é tratado. Partidas com ID de time inexistente são ignoradas com
  um aviso em `stderr`.
- **Memória**: toda alocação é verificada e tudo é liberado antes do fim do programa. Testado com
  AddressSanitizer e UndefinedBehaviorSanitizer, sem erros nem vazamentos.
