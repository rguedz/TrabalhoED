// Um time de futebol: identificação e estatísticas acumuladas. O saldo de gols e os pontos
// ganhos NÃO são armazenados: são sempre calculados a partir dos campos (ver abaixo).

#ifndef TEAM_H
#define TEAM_H

typedef struct team Team;

// Retorna um novo time com o id e o nome dados (o nome é copiado) e as 5 estatísticas
// (vitórias, empates, derrotas, gols marcados, gols sofridos) zeradas.
// Retorna NULL se faltar memória.
// Ownership: quem chamou (ou a coleção que guardar o time) libera com team_free.
Team *team_create(int id, const char *name);

// Acessos aos campos (um por campo).
int team_id(Team *t);
const char *team_name(Team *t);   // somente leitura
int team_wins(Team *t);
int team_draws(Team *t);
int team_losses(Team *t);
int team_goals_scored(Team *t);
int team_goals_conceded(Team *t);

// Registra o resultado de UMA partida do ponto de vista de t: soma os gols nos totais e
// incrementa exatamente um entre vitórias, empates e derrotas.
void team_register_match(Team *t, int goals_for, int goals_against);

// Saldo de gols (gols marcados - gols sofridos). Calculado na hora, nunca armazenado.
int team_goal_diff(Team *t);

// Pontos ganhos (3 * vitórias + empates). Calculado na hora, nunca armazenado.
int team_points(Team *t);

// Libera o time t (e o nome copiado). Aceita NULL.
void team_free(Team *t);

#endif
