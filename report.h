// Relatório: tabela de classificação (tela e CSV) e resumo do campeonato.

#ifndef REPORT_H
#define REPORT_H

#include "matchlist.h"
#include "teamlist.h"

// Imprime a tabela de classificação. "ranking" já deve estar ordenada.
void print_table(TeamList *ranking);

// Grava a tabela em "path" (CSV com cabeçalho, uma linha por time). Retorna 0 se deu certo
// e -1 se o arquivo não puder ser criado.
int write_table_csv(TeamList *ranking, const char *path);

// Imprime o resumo: partidas disputadas, campeão/líder, melhor ataque, melhor defesa e
// maior goleada. Se nenhuma partida foi disputada, imprime só a contagem e um aviso.
void print_summary(TeamList *ranking, MatchList *matches);

#endif
