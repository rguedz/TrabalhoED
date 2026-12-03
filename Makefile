# Compilador
CC = gcc

# Flags: avisos ligados; -MMD -MP geram dependências dos .h (recompila se um header mudar)
CFLAGS = -Wall -Wextra -MMD -MP

# Arquivos-fonte
SRCS = main.c loader.c standings.c report.c team.c teamlist.c match.c matchlist.c

# Objetos e arquivos de dependência
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

# Nome do executável
TARGET = campeonato

.PHONY: all compile run clean

# Alvo padrão: compila e executa
all: compile run

# Só compila
compile: $(TARGET)

# Executa (compila antes, se preciso)
run: $(TARGET)
	./$(TARGET)

# Remove objetos, dependências, executável e a saída gerada
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET) classificacao.csv

# .c -> .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Liga os objetos
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

-include $(DEPS)
