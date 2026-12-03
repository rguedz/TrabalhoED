#include "loader.h"
#include "report.h"
#include "standings.h"
#include <stdio.h>

int main(void) {
    // 1. Carga
    TeamList *teams = load_teams("times.csv");
    if (teams == NULL) {
        fprintf(stderr, "Erro: nao foi possivel ler times.csv\n");
        return 1;
    }
    MatchList *matches = load_matches("partidas.csv");
    if (matches == NULL) {
        fprintf(stderr, "Erro: nao foi possivel ler partidas.csv\n");
        tl_free(teams);
        return 1;
    }

    // 2. Apuração
    apply_matches(teams, matches);

    // 3. Classificação
    TeamList *ranking = rank_teams(teams);
    if (ranking == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        ml_free(matches);
        tl_free(teams);
        return 1;
    }

    // 4. Relatório
    print_table(ranking);
    print_summary(ranking, matches);
    if (write_table_csv(ranking, "classificacao.csv") != 0)
        fprintf(stderr, "Erro: nao foi possivel gravar classificacao.csv\n");

    // "ranking" guarda os mesmos ponteiros de "teams": só "teams" libera os times.
    tl_free_keep_teams(ranking);
    tl_free(teams);
    ml_free(matches);
    return 0;
}
