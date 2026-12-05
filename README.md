# Resident Evil – Trabalho Prático de Prog2 (2026/2)

Jogo em C com raylib: um entregador de suprimentos médicos numa cidade
tomada por zumbis.

## Integrantes
* Maria Luisa Gomes de Almeida Saturnino - 126033640
* Miguel Pereira de Azevedo - 126107805
* Pedro Lucas Dias de Oliveira - 126033975
* Thales Aragão Campos - 126249843
* Yago da Silva Pedro - 126177868

## Dependências
- Compilador C (gcc)
- raylib (versão 6.2) – como instalar no Linux/Windows/macOS

## Compilação
Pré-requisito: raylib instalada (no Windows, instalador oficial em C:\raylib).
Use o terminal do w64devkit (Windows) ou o terminal comum (Linux) na pasta do projeto:

    make

## Execução
    ./resident_evil.exe      (Windows)
    ./resident_evil          (Linux)
Os arquivos mapa1.txt, mapa2.txt... devem estar na pasta de onde o jogo é executado.

## Controles
- Setas / WASD: mover (prioridade com várias teclas: ex. cima > baixo > esquerda > direita)
- ESPAÇO: coletar / entregar
- TAB: abrir menu
- Menu: N novo jogo, C carregar, S salvar, Q sair, V voltar

## Organização dos arquivos
* fase.c - Yago Pedro
* fase.h - Yago Pedro
* jogo.c - Maria Luisa
* jogo.h - Maria Luisa
* main.c - Maria Luisa
* mapa.c - Maria Luisa
* mapa.h - Maria Luisa
* save.h - Maria Luisa
* tipos.h - Maria Luisa
* zumbi.c - Yago Pedro
* zumbi.h - Yago Pedro


## Formato do mapa e do save

## Testes
    make teste
Roda os testes das partes sem gráfico (ciclo de vida da partida, carregamento do save, cronômetro, conclusão de fase, colisão, reinício por tempo e movimento dos zumbis).
Deve ser executado na raiz do projeto, onde estão os mapas.