#include "matchlist.h"
#include <stdlib.h>

struct node {
    Match *match;
    struct node *next;
};

struct matchlist {
    struct node *first;
    struct node *last;   // com o último guardado, ml_append é O(1) (preserva a ordem do arquivo)
    int size;
};

MatchList *ml_create(void) {
    MatchList *ml = malloc(sizeof(MatchList));
    if (ml == NULL)
        return NULL;
    ml->first = NULL;
    ml->last = NULL;
    ml->size = 0;
    return ml;
}

void ml_append(MatchList *ml, Match *m) {
    struct node *n = malloc(sizeof(struct node));
    if (n == NULL)
        return;
    n->match = m;
    n->next = NULL;

    if (ml->last == NULL)       // lista vazia
        ml->first = n;
    else
        ml->last->next = n;
    ml->last = n;
    ml->size++;
}

int ml_size(MatchList *ml) {
    return ml->size;
}

Match *ml_get(MatchList *ml, int i) {
    if (i < 0 || i >= ml->size)
        return NULL;
    struct node *n = ml->first;
    for (int k = 0; k < i; k++)
        n = n->next;
    return n->match;
}

void ml_free(MatchList *ml) {
    if (ml == NULL)
        return;
    struct node *n = ml->first;
    while (n != NULL) {
        struct node *next = n->next;   // guarda o próximo antes de liberar o nó
        match_free(n->match);
        free(n);
        n = next;
    }
    free(ml);
}
