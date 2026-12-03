#include "loader.h"
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 256
#define NAME_SIZE 50

// Lê (e descarta) a linha de cabeçalho. Retorna 0 se o arquivo estiver completamente vazio.
static int skip_header(FILE *f) {
    char line[LINE_SIZE];
    return fgets(line, sizeof line, f) != NULL;
}

// Linhas em branco (ex.: uma quebra de linha sobrando no fim do arquivo) são ignoradas.
static int is_blank(const char *line) {
    return line[strspn(line, " \t\r\n")] == '\0';
}

TeamList *load_teams(const char *path) {
    FILE *f = fopen(path, "rt");
    if (f == NULL)
        return NULL;

    TeamList *teams = tl_create();
    if (teams == NULL) {
        fclose(f);
        return NULL;
    }

    char line[LINE_SIZE];
    if (skip_header(f)) {
        while (fgets(line, sizeof line, f) != NULL) {
            if (is_blank(line))
                continue;

            int id;
            char name[NAME_SIZE];
            // %49[^\r\n] pega o resto da linha (o nome pode ter espaços) sem o \r do Windows.
            if (sscanf(line, "%d,%49[^\r\n]", &id, name) != 2)
                continue;   // linha malformada: ignora

            Team *t = team_create(id, name);
            if (t == NULL) {
                tl_free(teams);
                fclose(f);
                return NULL;
            }
            tl_append(teams, t);
        }
    }
    fclose(f);
    return teams;
}

MatchList *load_matches(const char *path) {
    FILE *f = fopen(path, "rt");
    if (f == NULL)
        return NULL;

    MatchList *matches = ml_create();
    if (matches == NULL) {
        fclose(f);
        return NULL;
    }

    char line[LINE_SIZE];
    if (skip_header(f)) {
        while (fgets(line, sizeof line, f) != NULL) {
            if (is_blank(line))
                continue;

            int id, team1, team2, goals1, goals2;
            if (sscanf(line, "%d,%d,%d,%d,%d", &id, &team1, &team2, &goals1, &goals2) != 5)
                continue;   // linha malformada: ignora

            Match *m = match_create(id, team1, team2, goals1, goals2);
            if (m == NULL) {
                ml_free(matches);
                fclose(f);
                return NULL;
            }
            ml_append(matches, m);
        }
    }
    fclose(f);
    return matches;
}
