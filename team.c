#include "team.h"
#include <stdlib.h>
#include <string.h>

// Os campos só existem aqui dentro: team.h expõe apenas o tipo opaco.
struct team {
    int id;
    char *name;          // cópia própria do nome (o buffer de quem criou é reaproveitado)
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = malloc(sizeof(Team));
    if (t == NULL)
        return NULL;

    t->name = malloc(strlen(name) + 1);   // +1 para o '\0'
    if (t->name == NULL) {
        free(t);
        return NULL;
    }
    strcpy(t->name, name);

    t->id = id;
    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;
    return t;
}

int team_id(Team *t) { return t->id; }
const char *team_name(Team *t) { return t->name; }
int team_wins(Team *t) { return t->wins; }
int team_draws(Team *t) { return t->draws; }
int team_losses(Team *t) { return t->losses; }
int team_goals_scored(Team *t) { return t->goals_scored; }
int team_goals_conceded(Team *t) { return t->goals_conceded; }

void team_register_match(Team *t, int goals_for, int goals_against) {
    t->goals_scored += goals_for;
    t->goals_conceded += goals_against;

    // Cada partida cai em exatamente um dos três casos.
    if (goals_for > goals_against)
        t->wins++;
    else if (goals_for == goals_against)
        t->draws++;
    else
        t->losses++;
}

// Calculados a partir dos campos para nunca ficarem desatualizados em relação a eles.
int team_goal_diff(Team *t) {
    return t->goals_scored - t->goals_conceded;
}

int team_points(Team *t) {
    return 3 * t->wins + t->draws;
}

void team_free(Team *t) {
    if (t == NULL)
        return;
    free(t->name);   // primeiro a string interna...
    free(t);         // ...depois o registro, senão perderíamos o acesso ao name
}
