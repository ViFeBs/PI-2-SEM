#ifndef H_STAGE_3
#define H_STAGE_3

#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/keyboard.h>
#include <allegro5/allegro_font.h>
#include <math.h>
#include <string.h>
#include "Structs.h"

void desenhaEstantes(ALLEGRO_BITMAP* spriteInimigos);
void fase_3(Inimigo* inimigos[], ALLEGRO_FONT* font, bool* condicao, Player* p1, bool* inventarioCheio, int lifebar, ALLEGRO_BITMAP* spriteInimigos, ALLEGRO_BITMAP* card, Porta* porta, char* inimigosCapturados, ALLEGRO_EVENT* event, ALLEGRO_EVENT_QUEUE* fila);

#endif
