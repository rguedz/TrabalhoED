// Apuração das partidas e classificação dos times.

#ifndef STANDINGS_H
#define STANDINGS_H

#include "matchlist.h"
#include "teamlist.h"

// Percorre as partidas e atualiza as estatísticas dos dois times de cada uma.
// Partidas que citam um ID de time inexistente (ou o mesmo time dos dois lados) são
// ignoradas, com um aviso em stderr.
void apply_matches(TeamList *teams, MatchList *matches);

// Devolve uma NOVA lista com os mesmos times, ordenada pelos critérios do enunciado:
// PG, vitórias, saldo, gols marcados (todos decrescentes) e, por fim, menor ID.
// Ownership: os times continuam pertencendo a "teams"; a lista devolvida só guarda
// ponteiros e deve ser liberada com tl_free_keep_teams (nunca com tl_free).
// Retorna NULL se faltar memória.
TeamList *rank_teams(TeamList *teams);

#endif
