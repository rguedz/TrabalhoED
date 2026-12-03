#include "teamlist.h"
#include <stdlib.h>

// Nó da lista: aponta para o time e para os vizinhos nos dois sentidos.
struct node {
    Team *team;
    struct node *next;
    struct node *prev;
};

struct teamlist {
    struct node *first;
    struct node *last;   // guardar o último torna tl_append O(1)
    int size;
};

TeamList *tl_create(void) {
    TeamList *tl = malloc(sizeof(TeamList));
    if (tl == NULL)
        return NULL;
    tl->first = NULL;
    tl->last = NULL;
    tl->size = 0;
    return tl;
}

// Cria um nó solto (sem ligações) para o time t.
static struct node *node_create(Team *t) {
    struct node *n = malloc(sizeof(struct node));
    if (n == NULL)
        return NULL;
    n->team = t;
    n->next = NULL;
    n->prev = NULL;
    return n;
}

void tl_append(TeamList *tl, Team *t) {
    struct node *n = node_create(t);
    if (n == NULL)
        return;

    n->prev = tl->last;
    if (tl->last == NULL)       // lista vazia: o novo nó é também o primeiro
        tl->first = n;
    else
        tl->last->next = n;
    tl->last = n;
    tl->size++;
}

void tl_insert_sorted(TeamList *tl, Team *t, TeamCompare cmp) {
    struct node *n = node_create(t);
    if (n == NULL)
        return;

    // Procura o primeiro nó que deve vir DEPOIS de t. Como só paramos em cmp < 0 (estrito),
    // um empate faz t passar à frente e entrar depois dos equivalentes.
    struct node *after = tl->first;
    while (after != NULL && cmp(t, after->team) >= 0)
        after = after->next;

    if (after == NULL) {
        // Nenhum nó vem depois de t: entra no fim (cobre também a lista vazia).
        n->prev = tl->last;
        if (tl->last == NULL)
            tl->first = n;
        else
            tl->last->next = n;
        tl->last = n;
    } else {
        // Entra imediatamente antes de "after".
        n->next = after;
        n->prev = after->prev;
        if (after->prev == NULL)   // "after" era o primeiro: n vira o novo primeiro
            tl->first = n;
        else
            after->prev->next = n;
        after->prev = n;
    }
    tl->size++;
}

int tl_size(TeamList *tl) {
    return tl->size;
}

Team *tl_get(TeamList *tl, int i) {
    if (i < 0 || i >= tl->size)
        return NULL;

    // Aproveita a lista dupla: começa pela ponta mais próxima de i.
    struct node *n;
    if (i < tl->size / 2) {
        n = tl->first;
        for (int k = 0; k < i; k++)
            n = n->next;
    } else {
        n = tl->last;
        for (int k = tl->size - 1; k > i; k--)
            n = n->prev;
    }
    return n->team;
}

Team *tl_find_by_id(TeamList *tl, int id) {
    for (struct node *n = tl->first; n != NULL; n = n->next)
        if (team_id(n->team) == id)
            return n->team;
    return NULL;
}

// Percorre a lista liberando os nós; free_teams decide se os times também são liberados.
static void free_nodes(TeamList *tl, int free_teams) {
    struct node *n = tl->first;
    while (n != NULL) {
        struct node *next = n->next;   // guarda o próximo ANTES de liberar o nó atual
        if (free_teams)
            team_free(n->team);
        free(n);
        n = next;
    }
    free(tl);
}

void tl_free(TeamList *tl) {
    if (tl != NULL)
        free_nodes(tl, 1);
}

void tl_free_keep_teams(TeamList *tl) {
    if (tl != NULL)
        free_nodes(tl, 0);
}
