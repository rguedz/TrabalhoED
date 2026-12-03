#include "standings.h"
#include <stdio.h>

void apply_matches(TeamList *teams, MatchList *matches) {
    for (int i = 0; i < ml_size(matches); i++) {
        Match *m = ml_get(matches, i);
        Team *t1 = tl_find_by_id(teams, match_team1(m));
        Team *t2 = tl_find_by_id(teams, match_team2(m));

        if (t1 == NULL || t2 == NULL || t1 == t2) {
            fprintf(stderr, "Aviso: partida %d ignorada (times invalidos: %d x %d)\n",
                    match_id(m), match_team1(m), match_team2(m));
            continue;
        }

        // Cada partida é registrada pelo ponto de vista de cada time.
        team_register_match(t1, match_goals1(m), match_goals2(m));
        team_register_match(t2, match_goals2(m), match_goals1(m));
    }
}

// Critérios de desempate em cascata: o primeiro que diferenciar os times decide.
// Retorna negativo quando "a" deve ficar à frente de "b".
static int compare_standings(Team *a, Team *b) {
    if (team_points(a) != team_points(b))
        return team_points(b) - team_points(a);           // 1. mais pontos
    if (team_wins(a) != team_wins(b))
        return team_wins(b) - team_wins(a);               // 2. mais vitórias
    if (team_goal_diff(a) != team_goal_diff(b))
        return team_goal_diff(b) - team_goal_diff(a);     // 3. maior saldo
    if (team_goals_scored(a) != team_goals_scored(b))
        return team_goals_scored(b) - team_goals_scored(a);   // 4. mais gols marcados
    return team_id(a) - team_id(b);                       // 5. menor ID
}

TeamList *rank_teams(TeamList *teams) {
    TeamList *ranking = tl_create();
    if (ranking == NULL)
        return NULL;

    // Inserção ordenada: cada time entra já na posição certa, sem algoritmo de ordenação à parte.
    for (int i = 0; i < tl_size(teams); i++)
        tl_insert_sorted(ranking, tl_get(teams, i), compare_standings);
    return ranking;
}
