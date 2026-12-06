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

## Tela do jogo
Grade de 20x40 blocos de 40 px, com HUD de 80 px embaixo (janela de 1600x880).
Se o monitor for menor, a janela abre reduzida proporcionalmente. Ela também pode ser
redimensionada ou maximizada: o jogo acompanha sem distorcer, com faixas pretas nas sobras.
- Paredes: blocos azul-escuros.
- Entregador: círculo amarelo P.
- Zumbis: desenho animado de pé, com paletó rasgado, gravata, olhos esbugalhados e braços esticados para onde andam.
- Kits: quadrados pequenos a/b/c. Abrigos: quadrados grandes A/B/C (azul, laranja e roxo).
- Portões: entre dois pilares de pedra; abertos mostram a grade levantada e a passagem iluminada de verde; fechados mostram a grade de ferro com cadeado amarelo e luz vermelha.
- Saída S: cinza quando bloqueada, verde quando liberada.
- Abrigo ou saída ocupados ganham contorno vermelho.
- HUD: vidas, pontos, fase, tempo, kits pendentes, avisos, carga (da base para o topo,
  com o topo em amarelo) e estado dos portões.

## Laço principal e telas
O programa abre no menu e tem as telas de menu, como jogar, jogo, vitória e derrota. Movimentos e cronômetro
usam o tempo decorrido entre quadros (GetFrameTime), e o menu pausa toda a simulação.
Ordem de cada atualização: portões, movimentos, tempo esgotado ou colisão, coleta/entrega e evacuação.

Todas as partes do jogo já estão integradas.

## Portões
Todos os portões seguem o mesmo ciclo: 4 s abertos e 4 s fechados, começando abertos.
Portão fechado impede a entrada, sem causar dano. Quem está nele quando fecha pode sair,
mas só volta a entrar quando reabrir. O menu pausa o ciclo, e uma fase nova ou reiniciada
por falta de tempo começa com os portões abertos.

## Controles
- Setas / WASD: mover (com várias teclas, a prioridade é cima > baixo > esquerda > direita)
- ESPAÇO: coletar / entregar
- TAB: abrir o menu (pausa)
- Menu: N novo jogo, C carregar, S salvar, V voltar, Q sair (S e V só com partida ativa)
- Menu: H abre a tela "Como jogar" (controles, regras, velocidades e pontuação). ENTER, ESC ou H voltam ao menu
- Menu: I liga ou desliga os "zumbis inteligentes" (extra opcional, começa desligado)
- Vitória ou derrota: ENTER volta ao menu

## Organização dos arquivos
* audio.c - Miguel
* audio.h - Miguel
* ajuda.c - Maria Luisa
* ajuda.h - Maria Luisa
* carregar.c - Maria Luisa
* colisao.c - Miguel
* colisao.h - Miguel
* entregador.c - Thales
* entregador.h - Thales
* escala.c - Pedro Lucas
* escala.h - Pedro Lucas
* fase.c - Yago Pedro
* fase.h - Yago Pedro
* jogo.c - Maria Luisa
* jogo.h - Maria Luisa
* kits.c - Thales
* kits.h - Thales
* main.c - Pedro Lucas
* mapa.c - Maria Luisa
* mapa.h - Maria Luisa
* menu.c - Miguel
* menu.h - Miguel
* menu_acoes.c - Miguel
* portao.c - Pedro Lucas
* portao.h - Pedro Lucas
* render.c - Pedro Lucas
* render.h - Pedro Lucas
* salvar.c - Miguel
* save.h - Maria Luisa
* tipos.h - Maria Luisa
* zumbi.c - Yago Pedro
* zumbi.h - Yago Pedro


## Tela Como jogar
No menu, a tecla H abre uma tela com o objetivo, os controles, as regras de coleta e entrega,
as velocidades do entregador por carga (4, 3, 2 e 1 bloco por segundo), zumbis, portões,
pontuação, vidas, tempo, fases e a legenda do mapa. Ela não afeta a partida em andamento.

## Extra: zumbis inteligentes
Opcional, desligado por padrão (o jogo normal segue a seção 2.9 da especificação). Com a tecla I no menu,
os zumbis que estiverem na mesma linha ou coluna do entregador, sem parede nem portão fechado no caminho,
passam a andar na direção dele. A velocidade continua sendo 2 blocos por segundo e o contato segue as mesmas regras.
A opção vale para novo jogo e carregar, mas não é gravada no save.

## Formato do mapa e do save
Mapa (mapa1.txt, mapa2.txt, ...): a primeira linha é o tempo limite em segundos, seguida de
20 linhas de 40 caracteres: espaço (piso), # (parede), P (entregador), Z (zumbi),
a/b/c (kits), A/B/C (abrigos), D (portão) e S (saída).

Save (save.bin): binário com assinatura e versão; a ordem dos dados está descrita em src/save.h.

## Testes
    make teste
Compila e roda todos os testes de testes/: leitura do mapa, ciclo da partida, salvar e carregar,
movimento do entregador, kits, zumbis, portões, cronômetro e colisão, uma partida completa
automática, saves corrompidos, vazamento de memória e redimensionamento da janela. Nenhum abre janela. Pode demorar alguns minutos.
Deve ser executado na raiz do projeto, onde estão os mapas.