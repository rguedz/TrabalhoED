# Fechando o Campeonato

**Trabalho de Programação**  
IFES – Campus Serra | Coordenadoria de Informática  
**Professor:** Thiago M. Paixão

---

## Integrantes

| Aluna | Matrícula |
|---|---|
| Rafaela Guedes de Souza | `20252BSI0356` |
| Maria Caitana Pascoal Banhos | `20252BSI0062` |

## Sobre o projeto

O programa lê os arquivos `times.csv` e `partidas.csv`, calcula os resultados de cada time e organiza a classificação do campeonato. No final, mostra a tabela e um resumo na tela e também salva a classificação no arquivo `classificacao.csv`.

## Como executar

**Requisitos:** Linux (testado com GCC e `make`).

Na pasta do projeto, utilize um dos comandos abaixo:

| Comando | O que faz |
|---|---|
| `make` | Compila e executa o programa. |
| `make compile` | Apenas compila e gera `./campeonato`. |
| `make run` | Executa o programa. |
| `make clean` | Remove os arquivos-objeto, o executável e `classificacao.csv`. |

> **Importante:** `times.csv` e `partidas.csv` devem estar na mesma pasta de onde o programa é executado.
>
> Para testar outro cenário, copie o arquivo correspondente para `partidas.csv` (`partidas_vazio.csv`, `partidas_parcial.csv` ou `partidas_completo.csv`).

## Estrutura do repositório

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Orquestra as quatro etapas: carga, apuração, classificação e relatório; libera a memória. |
| `team.h/.c` | TAD `Team`. |
| `teamlist.h/.c` | TAD `TeamList` (lista duplamente encadeada de times). |
| `match.h/.c` | TAD `Match`. |
| `matchlist.h/.c` | TAD `MatchList` (lista encadeada de partidas). |
| `loader.h/.c` | Leitura dos dois arquivos CSV. |
| `standings.h/.c` | Apuração das partidas e ordenação da classificação. |
| `report.h/.c` | Tabela na tela, `classificacao.csv` e resumo. |
| `Makefile` | Compilação (gera `campeonato`). |
| `times.csv`, `partidas.csv` | Dados de entrada. |

## Principais TADs

Os TADs deixam os detalhes das estruturas nos arquivos `.c`. Nos arquivos `.h` ficam as funções que podem ser usadas pelas outras partes do programa.

### Team

Armazena o id, o nome (cópia alocada) e as 5 estatísticas (V, E, D, GM, GS). Saldo de gols e pontos **não são armazenados**: `team_goal_diff` e `team_points` calculam na hora. `team_register_match` atualiza as estatísticas de um time a partir do resultado de uma partida.

### TeamList

Lista duplamente encadeada com ponteiros para o primeiro e o último nó (`tl_append` em O(1); `tl_get` começa pela ponta mais próxima do índice). Oferece também `tl_insert_sorted` (inserção ordenada com função de comparação) e `tl_find_by_id`.

### Match

Armazena o id, os dois IDs de time e os gols de cada lado.

### MatchList

Lista simplesmente encadeada, com ponteiro para o último nó para manter a ordem do arquivo com inserção em O(1).

## Como o programa foi organizado

- **Classificação:** os times são inseridos em uma nova lista já na posição correta. A comparação considera primeiro os pontos, depois as vitórias, o saldo de gols, os gols marcados e, por último, o menor ID.
- **Memória:** a lista de classificação usa os mesmos ponteiros dos times da lista original. Por isso, ao terminar, a lista auxiliar libera somente seus nós e a lista original libera os times.
- **Resumo:** em caso de empate no melhor ataque ou na melhor defesa, fica o time que aparece primeiro na classificação. Para a maior goleada, fica a primeira partida encontrada.
- **Campeão ou líder:** o programa considera que os times jogam entre si uma vez. Se todas as partidas previstas já foram disputadas, mostra o campeão; caso contrário, mostra o líder atual.
- **Alinhamento:** a tabela considera os caracteres acentuados para manter as colunas alinhadas.
- **Leitura dos CSV:** a primeira linha (cabeçalho) é descartada; linhas em branco e malformadas são ignoradas; `\r\n` do Windows é tratado. Partidas com ID de time inexistente são ignoradas com um aviso em `stderr`.
- **Memória:** as estruturas são alocadas dinamicamente e liberadas ao final da execução.
