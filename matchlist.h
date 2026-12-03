// Uma coleção de partidas na ordem do arquivo, implementada com lista simplesmente encadeada.

#ifndef MATCHLIST_H
#define MATCHLIST_H

#include "match.h"

typedef struct matchlist MatchList;

// Retorna uma nova coleção vazia (NULL se faltar memória).
MatchList *ml_create(void);

// Insere a partida m no fim de ml.
// Ownership: ml passa a ser dona de m (ver ml_free).
void ml_append(MatchList *ml, Match *m);

// Retorna o número de partidas em ml.
int ml_size(MatchList *ml);

// Retorna a partida na posição i (ordem de inserção), ou NULL se i for inválido.
// Ownership: a partida continua pertencendo a ml.
Match *ml_get(MatchList *ml, int i);

// Libera ml e todas as partidas guardadas nela. Custo: O(n).
void ml_free(MatchList *ml);

#endif
