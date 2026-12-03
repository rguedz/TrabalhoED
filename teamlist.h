// Uma coleção ordenada de times, implementada com lista duplamente encadeada.

#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"

typedef struct teamlist TeamList;

// Função de comparação usada na inserção ordenada: retorna um valor negativo se a deve
// ficar ANTES de b na lista, e um valor positivo (ou zero) caso contrário.
typedef int (*TeamCompare)(Team *a, Team *b);

// Retorna uma nova coleção vazia (NULL se faltar memória).
TeamList *tl_create(void);

// Insere o time t no fim de tl.
// Ownership: tl passa a ser dona de t (ver tl_free).
void tl_append(TeamList *tl, Team *t);

// Insere t em tl mantendo-a ordenada segundo cmp. Com a lista já ordenada, t entra antes do
// primeiro elemento que "deve vir depois dele". Empates por cmp ficam na ordem de inserção.
// Ownership: tl passa a ser dona de t, a menos que tl seja liberada com tl_free_keep_teams.
void tl_insert_sorted(TeamList *tl, Team *t, TeamCompare cmp);

// Retorna o número de times em tl.
int tl_size(TeamList *tl);

// Retorna o time na posição i (ordem da lista), ou NULL se i for inválido.
// Ownership: o time continua pertencendo a tl.
Team *tl_get(TeamList *tl, int i);

// Retorna o time com o id dado, ou NULL se não existir. Custo: O(n).
Team *tl_find_by_id(TeamList *tl, int id);

// Libera tl e todos os times guardados nela. Custo: O(n).
void tl_free(TeamList *tl);

// Libera apenas tl e seus nós, SEM liberar os times. Serve para uma lista auxiliar (como a
// da classificação) que guarda os mesmos ponteiros de outra lista, evitando free duplo.
void tl_free_keep_teams(TeamList *tl);

#endif
