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

# Testes das partes sem grafico (nao precisam da raylib). Rodar na raiz do projeto.
teste:
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c testes/stub_mapa.c testes/teste_jogo.c -o teste_jogo
	./teste_jogo
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c src/carregar.c testes/stub_mapa.c testes/teste_carregar.c -o teste_carregar
	./teste_carregar
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c src/mapa.c src/fase.c testes/teste_fase.c -o teste_fase -lm
	./teste_fase
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c src/mapa.c testes/teste_zumbi.c -o teste_zumbi
	./teste_zumbi
	$(CC) $(CFLAGS) src/jogo.c src/zumbi.c src/mapa.c src/portao.c testes/teste_portao.c -o teste_portao
	./teste_portao

clean:
	rm -f src/*.o src/*.d *.d $(TARGET) teste_jogo teste_jogo.exe teste_carregar teste_carregar.exe teste_fase teste_fase.exe teste_zumbi teste_zumbi.exe teste_portao teste_portao.exe teste_save.bin