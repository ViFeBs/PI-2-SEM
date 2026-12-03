#include "stage-1.h"
#include "utils.h"
#include <string.h>


bool lendo = false;

//desenha as 4 estantes de livros da fase intermediaria
//(fica separado para o menu poder usar o mesmo cenario de fundo)
void desenhaEstantes(ALLEGRO_BITMAP* spriteInimigos) {
    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        58,                                   // Largura do recorte
        65,                                    // Altura do recorte
        150, 100,                               // Onde desenhar na tela
        200, 200,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        58,                                   // Largura do recorte
        65,                                    // Altura do recorte
        850, 100,                               // Onde desenhar na tela
        200, 200,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        58,                                   // Largura do recorte
        65,                                    // Altura do recorte
        150, 400,                               // Onde desenhar na tela
        200, 200,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        58,                                   // Largura do recorte
        65,                                    // Altura do recorte
        850, 400,                               // Onde desenhar na tela
        200, 200,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );
}


void fase_3(Inimigo* inimigos[], ALLEGRO_FONT* font, bool* condicao, Player* p1, bool* inventarioCheio, int lifebar, ALLEGRO_BITMAP* spriteInimigos, ALLEGRO_BITMAP* card, Porta* porta, char* inimigosCapturados, ALLEGRO_EVENT* event, ALLEGRO_EVENT_QUEUE* fila) {

    ALLEGRO_COLOR red = al_map_rgb(255, 0, 0);
    ALLEGRO_COLOR yellow = al_map_rgb(227, 176, 36);
    ALLEGRO_COLOR black = al_map_rgb(0, 0, 0);

    //as 4 estantes de livros (o mesmo desenho aparece no fundo do menu)
    desenhaEstantes(spriteInimigos);

    //interação com os livros
    //al_draw_filled_rectangle(150, 220, 360, 410, yellow);
    //al_draw_filled_rectangle(p1.x - 45, p1.y + 47, p1.x + 40, p1.y - 44, yellow);

    

    //"Porta"
    if (!(*condicao))
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, yellow);
    else
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, black);


    if ((*inventarioCheio)) {
        desenhaTextoGrande(font, red, 640, 640, 2, "Inventario Cheio");
    }

    if (collide(p1->x - 45, p1->y + 47, p1->x + 40, p1->y - 44, 150, 220, 360, 410)) {
        desenhaTextoGrande(font, red, p1->x + 50, p1->y - 60, 2, "Aperte E para Interagir");
    }

    animaJogador(p1, spriteInimigos);
    //exibe dica
    if (lendo) {
        al_draw_scaled_bitmap(
            spriteInimigos,                     // A sprite sheet carregada
            60, 620,                           // Posição X e Y do quadro na imagem original
            100,                                   // Largura do recorte
            60,                                    // Altura do recorte
            100, -20,                               // Onde desenhar na tela
            1200, 700,                          // Escala
            0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
        );

        desenhaTextoGrande(font, black, 450, 160, 2, "Simple Present (presente simples)");

        desenhaTextoGrande(font, black, 600, 260, 2, "Utilizado para falar sobre hábitos, rotinas e fatos gerais.");
        desenhaTextoGrande(font, black, 600, 360, 2, "   Sujeito          Regra           Exemplo");
        desenhaTextoGrande(font, black, 600, 460, 2, "I / You / We / They  Verbo normal    I play soccer");   
        desenhaTextoGrande(font, black, 600, 560, 2, "      He / She / It        Verbo + S     She plays soccer.");
                                                               
    }

    switch (event->type) {
        case ALLEGRO_EVENT_KEY_DOWN:
            if (event->keyboard.keycode == ALLEGRO_KEY_E) {
                if (collide(p1->x - 45, p1->y + 47, p1->x + 40, p1->y - 44, 150, 220, 360, 410)) {
                    lendo = true;
                }
            }


            if (event->keyboard.keycode == ALLEGRO_KEY_Q) {
                lendo = false;
            }
    }

    //animaInimigos(inimigos, spriteInimigos);
    //exibeInventario(inimigosCapturados, spriteInimigos);
}