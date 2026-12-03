// Uma partida já disputada, com os campos do arquivo partidas.csv.

#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

// Retorna uma nova partida (NULL se faltar memória).
// id: identificador da partida; team1/team2: IDs dos times; goals1/goals2: gols de cada um.
Match *match_create(int id, int team1, int team2, int goals1, int goals2);

int match_id(Match *m);
int match_team1(Match *m);
int match_team2(Match *m);
int match_goals1(Match *m);
int match_goals2(Match *m);

// Diferença absoluta de gols da partida (usada para achar a maior goleada).
int match_goal_margin(Match *m);

// Libera a partida m. Aceita NULL.
void match_free(Match *m);

#endif
