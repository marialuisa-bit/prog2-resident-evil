# Resident Evil – Trabalho Prático de Prog2 (2026/2)

Jogo em C com raylib: um entregador de suprimentos médicos numa cidade tomada por zumbis.
Ele coleta kits de três tipos (a, b, c), entrega cada um no abrigo da mesma letra e chega à
saída antes que o tempo acabe, fugindo dos zumbis e dos portões de contenção que abrem e fecham.

## Integrantes
* Maria Luisa Gomes de Almeida Saturnino - 126033640
* Miguel Pereira de Azevedo - 126107805
* Pedro Lucas Dias de Oliveira - 126033975
* Thales Aragão Campos - 126249843
* Yago da Silva Pedro - 126177868

## Dependências
- Compilador C (gcc) e make
- raylib 6.2 (vídeo e áudio), instalada no sistema:
  - Windows: instalador oficial da raylib em C:\raylib (use o terminal do w64devkit)
  - Linux: biblioteca raylib e as bibliotecas de sistema GL, X11, pthread, dl e rt
  - macOS: não testado

## Compilação
Na pasta do projeto:

    make

No Windows o caminho da raylib é C:/raylib/raylib; para outro local, use `make RAYLIB_PATH=caminho`.
Para apagar os arquivos gerados: `make clean`.

## Execução
    ./resident_evil.exe      (Windows)
    ./resident_evil          (Linux)

Rode a partir da pasta do projeto: os arquivos mapa1.txt, mapa2.txt... e a pasta audio/ precisam
estar no diretório de execução. Sem a pasta audio/, sem algum arquivo de som ou sem placa de som o jogo roda
normalmente, apenas sem esse som.

## Controles
- Setas / WASD: mover. Com várias teclas ao mesmo tempo, a prioridade é cima > baixo > esquerda > direita
- ESPAÇO: coletar o kit ou entregar no abrigo (uma ação por pressionamento)
- TAB: abrir o menu (pausa toda a simulação)
- Menu:
  - N novo jogo, C carregar, S salvar, V voltar, Q sair (S e V só com partida ativa)
  - H abre a tela "Como jogar"; ENTER, ESC ou H voltam ao menu
  - L abre o Leaderboard (os 10 melhores); ENTER, ESC ou L voltam ao menu
  - I liga ou desliga os "zumbis inteligentes" (extra opcional, começa desligado)
  - M liga ou muta o som (a opção aparece no menu como "Som: LIGADO" ou "Som: MUTADO")
- Vitória: digite até 3 iniciais (letras) e ENTER para entrar no ranking, BACKSPACE apaga e ESC pula. Depois,
  e na derrota, ENTER volta ao menu

## Regras do jogo
- Começa com 3 vidas, 0 pontos, carga vazia e na fase 1.
- O carrinho leva até 3 kits empilhados (pilha LIFO): só o do topo pode ser entregue, e o abrigo
  precisa ser do mesmo tipo. Passar sobre um kit não o coleta. Carga cheia, carga vazia ou tipo
  incompatível só mostram um aviso.
- Velocidade do entregador, conforme a carga: 0 kits = 4 blocos/s, 1 = 3, 2 = 2 e 3 = 1 bloco/s.
- Zumbis andam 2 blocos/s, seguem em frente e sorteiam outra direção ao bater; esperam 0,5 s no início.
- Portões: todos abrem e fecham juntos, 4 s abertos e 4 s fechados, começando abertos. Portão fechado
  impede a entrada, sem causar dano. Quem está nele quando fecha pode sair, mas só volta a entrar
  quando reabrir. O ciclo recomeça em fase nova ou reiniciada por falta de tempo.
- Pontos: +100 por kit entregue. Contato com zumbi: -50 pontos (sem ficar negativo) e -1 vida; os kits
  da carga voltam ao chão, e entregador e zumbis voltam ao início. Ao chegar à saída, o tempo restante
  (em segundos, arredondado para cima) vira pontuação.
- Contato: mesma célula, troca de lugar ou entrada numa célula que o zumbi acabou de deixar.
  No máximo uma vida por quadro, mesmo com vários zumbis.
- A saída S só libera quando não resta nenhum kit no chão nem na carga; basta entrar nela com tempo positivo.
- Tempo esgotado: -1 vida e a fase recomeça (kits no chão, portões abertos, tempo cheio), voltando
  à pontuação de quando a fase começou (sem o -50 da colisão).
- Prioridade no mesmo quadro: tempo esgotado, depois contato, depois coleta ou entrega, depois evacuação.
- Zerar as vidas é derrota. Concluir o último mapa é vitória, e então o jogador pode registrar a pontuação no ranking. Vidas e pontos passam de uma fase para a outra.

## Mapas
A pasta traz 3 mapas, usados em sequência: mapa1.txt (240 s, 2 zumbis, 4 portões), mapa2.txt (150 s,
5 zumbis, 7 portões) e mapa3.txt (120 s, 6 zumbis, 10 portões). O jogo funciona com qualquer quantidade
de mapas consecutivos: ao concluir o mapaN.txt ele tenta abrir o mapa(N+1).txt, e se não existir a partida
foi vencida. Sem o mapa1.txt aparece uma mensagem de erro e o jogo não começa.

Formato: a primeira linha é o tempo limite em segundos, seguida de exatamente 20 linhas de 40 caracteres:
espaço (piso), # (parede), P (entregador), Z (zumbi), a/b/c (kits), A/B/C (abrigos), D (portão) e S (saída).

## Tela do jogo
Grade de 20x40 blocos de 40 px, com HUD de 80 px embaixo (janela de 1600x880).
Se o monitor for menor, a janela abre reduzida proporcionalmente. Ela também pode ser
redimensionada ou maximizada: o jogo acompanha sem distorcer, com faixas pretas nas sobras.
- Paredes: blocos azul-escuros.
- Entregador: círculo amarelo P.
- Zumbis: desenho animado de pé, com paletó rasgado, gravata, olhos esbugalhados e braços esticados para onde andam.
- Kits: quadrados pequenos a/b/c. Abrigos: quadrados grandes A/B/C (azul, laranja e roxo).
- Portões: entre dois pilares de pedra; abertos mostram a grade levantada e a passagem iluminada de verde;
  fechados mostram a grade de ferro com cadeado amarelo e luz vermelha.
- Saída S: cinza quando bloqueada, verde quando liberada.
- Abrigo ou saída ocupados ganham contorno vermelho.
- HUD: vidas, pontos (6 dígitos), fase, tempo, kits pendentes, avisos, carga (da base para o topo,
  com o topo em amarelo) e estado dos portões.

## Telas e laço principal
O programa abre no menu e tem as telas de menu, como jogar, leaderboard, jogo, iniciais, vitória e derrota. A leitura do teclado e
o desenho acontecem a cada quadro, sem esperas; movimentos, portões e cronômetro usam o tempo decorrido
entre quadros (GetFrameTime), e o menu pausa toda a simulação sem descontar o tempo parado.
Ordem de cada atualização: portões, movimentos, contato, tempo esgotado ou colisão, coleta/entrega e evacuação.

### Tela Como jogar
No menu, a tecla H abre uma tela com o objetivo, os controles, as regras de coleta e entrega, as velocidades
do entregador por carga, zumbis, portões, pontuação, vidas, tempo, fases, o ranking (iniciais após a vitória,
Top 10 e tecla L do menu) e a legenda do mapa.
Ela não afeta a partida em andamento.

## Salvar e carregar
- S no menu grava a partida em save.bin; só essa opção sobrescreve o arquivo (Novo jogo não o apaga).
- C no menu restaura o save e continua no menu até V.
- O arquivo é binário, com assinatura "RESEVIL" e versão, e guarda tudo o necessário para retomar a partida
  pausada: fase, vidas, pontos, tempo restante, ciclo dos portões, intervalos dos movimentos, posições,
  direções dos zumbis, kits e a ordem da pilha. Os tempos são durações, nunca horários do sistema.
- Falhas de abertura, leitura ou gravação mostram uma mensagem e mantêm a partida atual.
  Ao carregar, o arquivo é conferido por inteiro (tamanho, intervalos, posições e pilha) antes de substituir a partida.
- A ordem dos dados está descrita em src/save.h.

## Extras (opcionais)
### Zumbis inteligentes (Maria Luisa)
Desligado por padrão (o jogo normal segue a seção 2.9 da especificação). Com a tecla I no menu, os zumbis que
estiverem na mesma linha ou coluna do entregador, sem parede nem portão fechado no caminho, passam a andar na
direção dele. A velocidade continua sendo 2 blocos por segundo e o contato segue as mesmas regras.
A opção vale para novo jogo e carregar, mas não é gravada no save.

### Sons e músicas (Miguel)
Os arquivos ficam na pasta audio/ (a lista também está em audio/LEIA-ME.txt). Todos são opcionais.
- Efeitos: coleta.wav (coletar kit), dano.mp3 (perder vida), "kit entregue.wav" (entregar kit),
  "saida liberada.mp3" (saída da fase liberada) e vitoria.wav (concluir o último mapa).
- Músicas das fases, em loop: "mapa1 musica.wav", "mapa2 musica.wav", "mapa3 musica.wav" (e "mapaN musica.wav"
  para a fase N). A música da fase atual toca durante o jogo, pausa no menu e na tela Como jogar, e para
  na vitória ou na derrota.
Pela tecla M do menu o som pode ser mutado (efeitos e músicas); a opção vale para novo jogo e carregar, mas não é
gravada no save.
Os nomes e os volumes ficam no topo de src/audio.c. Fonte dos sons: PREENCHER (autor e link).

### Ranking (Leaderboard) (Thales)
Ao vencer o último mapa o jogador digita até 3 iniciais e a pontuação entra na lista dos 10 melhores, que aparece
na tela de vitória, com a colocação destacada, e também no menu pela tecla L. O ranking fica em ranking.txt, um
arquivo texto criado ao lado do executável (uma linha por entrada: iniciais e pontos); sem o arquivo, a lista
começa vazia. Se não for possível gravar, o jogo avisa e continua. A derrota não entra no ranking.

### Visual (Pedro Lucas)
Zumbis desenhados de pé, com paletó rasgado, gravata, olhos esbugalhados e pernas que alternam ao andar.
Portões entre dois pilares: abertos mostram a grade levantada e a passagem verde; fechados, a grade de ferro
com cadeado e luz vermelha.

## Organização dos arquivos
Código em src/, mapas e ranking.txt na raiz, sons em audio/ e testes em testes/.
* ajuda.c, ajuda.h - Maria Luisa (tela Como jogar)
* audio.c, audio.h - Miguel (efeitos sonoros e músicas das fases)
* carregar.c - Maria Luisa (carregar o save com validação)
* colisao.c, colisao.h - Miguel (detecção de contato)
* entregador.c, entregador.h - Thales (movimento do entregador)
* escala.c, escala.h - Pedro Lucas (redimensionamento proporcional)
* fase.c, fase.h - Yago Pedro (colisão, cronômetro, tempo esgotado, evacuação)
* jogo.c, jogo.h - Maria Luisa (ciclo de vida da partida e sequência de fases)
* kits.c, kits.h - Thales (coleta, entrega e pilha)
* main.c - Pedro Lucas (laço principal e telas)
* mapa.c, mapa.h - Thales (leitura e validação do mapa)
* menu.c, menu.h, menu_acoes.c - Miguel (menu)
* portao.c, portao.h - Pedro Lucas (ciclo dos portões)
* ranking.c, ranking.h, ranking_tela.c, ranking_tela.h - Thales (ranking e leaderboard)
* render.c, render.h - Pedro Lucas (desenho do mapa e do HUD)
* salvar.c - Miguel (gravação do save)
* save.h - Maria Luisa (formato do save)
* tipos.h - Maria Luisa (estruturas e constantes)
* zumbi.c, zumbi.h - Yago Pedro (movimento dos zumbis)

Sem variáveis globais: todo o estado fica na estrutura Jogo, passada por parâmetro. Mapa, kits e zumbis são
alocados dinamicamente e liberados ao trocar de fase ou partida e ao sair.

## Testes
    make teste
Compila e roda todos os testes de testes/: leitura do mapa, ciclo da partida, salvar e carregar, movimento do
entregador, kits, zumbis (inclusive os inteligentes), portões, cronômetro, contato e colisão, menu, uma partida
completa jogada por um robô nos 3 mapas, saves corrompidos, vazamento de memória e redimensionamento da janela.
Nenhum abre janela. Pode demorar alguns minutos. Deve ser executado na raiz do projeto, onde estão os mapas.
