// Carga dos arquivos CSV de entrada. Nos dois arquivos a primeira linha é um cabeçalho e é ignorada.

#ifndef LOADER_H
#define LOADER_H

#include "matchlist.h"
#include "teamlist.h"

// Lê o arquivo de times (linhas "ID,Nome") e devolve a lista na ordem do arquivo.
// Retorna NULL se o arquivo não puder ser aberto ou se faltar memória.
// Ownership: quem chamou libera com tl_free.
TeamList *load_teams(const char *path);

// Lê o arquivo de partidas (linhas "ID,Time1,Time2,GolsTime1,GolsTime2") na ordem do arquivo.
// Um arquivo só com o cabeçalho gera uma lista vazia (campeonato não iniciado).
// Retorna NULL se o arquivo não puder ser aberto ou se faltar memória.
// Ownership: quem chamou libera com ml_free.
MatchList *load_matches(const char *path);

#endif
