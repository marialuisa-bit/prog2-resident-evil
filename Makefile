CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -g -Isrc -MMD -MP
TARGET  = resident_evil
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)

ifeq ($(OS),Windows_NT)
    TARGET  := $(TARGET).exe
    RAYLIB_PATH ?= C:/raylib/raylib
    CFLAGS  += -I$(RAYLIB_PATH)/src
    LDFLAGS = -L$(RAYLIB_PATH)/src
    LIBS    = -lraylib -lopengl32 -lgdi32 -lwinmm
else
    LDFLAGS =
    LIBS    = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJ:.o=.d)

# Testes (nao abrem janela nem usam a biblioteca raylib). Rodar na raiz do projeto.
# O make para no primeiro executavel com falha.
TESTES  = teste_mapa teste_jogo teste_carregar teste_salvar teste_entregador teste_kits \
          teste_zumbi teste_colisao teste_portao teste_fase teste_integracao teste_robustez teste_escala teste_menu teste_contato_fase
# modulos que nao dependem da raylib / todos os modulos sem tela (usam teclado falso)
BASE    = src/jogo.c src/mapa.c src/zumbi.c
LOGICA  = $(BASE) src/entregador.c src/kits.c src/fase.c src/portao.c src/salvar.c src/carregar.c
WRAP    = -Wl,--wrap=malloc,--wrap=calloc,--wrap=free

teste:
	$(CC) $(CFLAGS) $(BASE) testes/teste_mapa.c -o teste_mapa
	./teste_mapa
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c testes/stub_mapa.c testes/teste_jogo.c -o teste_jogo
	./teste_jogo
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c src/salvar.c src/carregar.c testes/stub_mapa.c testes/teste_carregar.c -o teste_carregar
	./teste_carregar
	$(CC) $(CFLAGS) $(BASE) src/salvar.c src/carregar.c testes/teste_salvar.c -o teste_salvar
	./teste_salvar
	$(CC) $(CFLAGS) $(BASE) src/entregador.c testes/teste_entregador.c -o teste_entregador
	./teste_entregador
	$(CC) $(CFLAGS) $(BASE) src/kits.c testes/teste_kits.c -o teste_kits
	./teste_kits
	$(CC) $(CFLAGS) $(BASE) testes/teste_zumbi.c -o teste_zumbi
	./teste_zumbi
	$(CC) $(CFLAGS) src/colisao.c testes/teste_colisao.c -o teste_colisao
	./teste_colisao
	$(CC) $(CFLAGS) $(BASE) src/portao.c testes/teste_portao.c -o teste_portao
	./teste_portao
	$(CC) $(CFLAGS) $(BASE) src/fase.c testes/teste_fase.c -o teste_fase -lm
	./teste_fase
	$(CC) $(CFLAGS) $(LOGICA) testes/teste_integracao.c -o teste_integracao -lm
	./teste_integracao
	$(CC) $(CFLAGS) $(BASE) src/fase.c src/portao.c src/salvar.c src/carregar.c testes/teste_robustez.c -o teste_robustez $(WRAP) -lm
	./teste_robustez
	$(CC) $(CFLAGS) src/escala.c testes/teste_escala.c -o teste_escala
	./teste_escala
	$(CC) $(CFLAGS) $(BASE) src/salvar.c src/carregar.c src/menu_acoes.c testes/teste_menu.c -o teste_menu
	./teste_menu
	$(CC) $(CFLAGS) $(BASE) src/entregador.c src/fase.c src/portao.c src/colisao.c testes/teste_contato_fase.c -o teste_contato_fase -lm
	./teste_contato_fase

clean:
	rm -f src/*.o src/*.d *.d $(TARGET) $(TESTES) $(TESTES:=.exe) teste_*.bin teste_*.tmp

.PHONY: all teste clean
