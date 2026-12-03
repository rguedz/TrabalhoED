#include "report.h"
#include <stdio.h>
#include <string.h>

#define NAME_WIDTH 15

// %-15s conta BYTES, não caracteres: "ESCorpiões" tem o "õ" em 2 bytes e sairia 1 coluna
// mais curto. Em UTF-8 todo byte de continuação tem o formato 10xxxxxx; descontá-los dá
// a largura visual real.
static int visual_width(const char *s) {
    int width = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++)
        if ((*p & 0xC0) != 0x80)
            width++;
    return width;
}

// Imprime s e completa com espaços até "width" colunas visuais.
static void print_padded(const char *s, int width) {
    printf("%s", s);
    for (int i = visual_width(s); i < width; i++)
        putchar(' ');
}

void print_table(TeamList *ranking) {
    printf("Pos ID  Time            V   E   D   GM  GS  S   PG\n");
    for (int i = 0; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);
        printf("%-4d%-4d", i + 1, team_id(t));
        print_padded(team_name(t), NAME_WIDTH + 1);   // +1: espaço antes da coluna V
        printf("%-4d%-4d%-4d%-4d%-4d%-4d%d\n",
               team_wins(t), team_draws(t), team_losses(t),
               team_goals_scored(t), team_goals_conceded(t),
               team_goal_diff(t), team_points(t));
    }
}

int write_table_csv(TeamList *ranking, const char *path) {
    FILE *f = fopen(path, "wt");
    if (f == NULL)
        return -1;

    fprintf(f, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");
    for (int i = 0; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);
        fprintf(f, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                i + 1, team_id(t), team_name(t),
                team_wins(t), team_draws(t), team_losses(t),
                team_goals_scored(t), team_goals_conceded(t),
                team_goal_diff(t), team_points(t));
    }
    fclose(f);
    return 0;
}

// Time com mais gols marcados. A comparação estrita (>) mantém o primeiro encontrado em
// caso de empate; como "ranking" está ordenada, esse é o mais bem classificado.
static Team *best_attack(TeamList *ranking) {
    Team *best = tl_get(ranking, 0);
    for (int i = 1; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);
        if (team_goals_scored(t) > team_goals_scored(best))
            best = t;
    }
    return best;
}

// Time com menos gols sofridos (mesma lógica de desempate do melhor ataque).
static Team *best_defense(TeamList *ranking) {
    Team *best = tl_get(ranking, 0);
    for (int i = 1; i < tl_size(ranking); i++) {
        Team *t = tl_get(ranking, i);
        if (team_goals_conceded(t) < team_goals_conceded(best))
            best = t;
    }
    return best;
}

// Partida com maior diferença de gols. Estrito (>): em empate vale a primeira do arquivo.
static Match *biggest_rout(MatchList *matches) {
    Match *best = ml_get(matches, 0);
    for (int i = 1; i < ml_size(matches); i++) {
        Match *m = ml_get(matches, i);
        if (match_goal_margin(m) > match_goal_margin(best))
            best = m;
    }
    return best;
}

void print_summary(TeamList *ranking, MatchList *matches) {
    int n = tl_size(ranking);
    int played = ml_size(matches);
    int total = n * (n - 1) / 2;   // todos contra todos, uma vez: n(n-1)/2 partidas

    printf("===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", played, total);

    if (played == 0) {
        printf("Nenhuma partida foi disputada ainda.\n");
        return;
    }

    Team *first = tl_get(ranking, 0);
    // "Campeão" só quando todas as partidas foram jogadas; antes disso é apenas o líder.
    printf("%s: %s (%d pontos)\n", played == total ? "Campeão" : "Líder",
           team_name(first), team_points(first));

    Team *attack = best_attack(ranking);
    printf("Melhor ataque: %s (%d gols marcados)\n", team_name(attack), team_goals_scored(attack));

    Team *defense = best_defense(ranking);
    printf("Melhor defesa: %s (%d gols sofridos)\n", team_name(defense), team_goals_conceded(defense));

    Match *rout = biggest_rout(matches);
    Team *t1 = tl_find_by_id(ranking, match_team1(rout));
    Team *t2 = tl_find_by_id(ranking, match_team2(rout));
    if (t1 != NULL && t2 != NULL)
        printf("Maior goleada: %s %d x %d %s\n", team_name(t1), match_goals1(rout),
               match_goals2(rout), team_name(t2));
}
