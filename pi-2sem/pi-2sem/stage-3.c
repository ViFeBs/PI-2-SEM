#include "stage-1.h"
#include "utils.h"
#include <string.h>

void fase_3(Inimigo* inimigos[], ALLEGRO_FONT* font, bool* condicao, Player p1, ALLEGRO_BITMAP* image, bool* inventarioCheio, int lifebar, ALLEGRO_BITMAP* spriteInimigos, ALLEGRO_BITMAP* card, Porta* porta, char* inimigosCapturados, ALLEGRO_EVENT* event) {

    ALLEGRO_COLOR red = al_map_rgb(255, 0, 0);
    ALLEGRO_COLOR yellow = al_map_rgb(227, 176, 36);
    ALLEGRO_COLOR black = al_map_rgb(0, 0, 0);

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        80,                                   // Largura do recorte
        80,                                    // Altura do recorte
        150, 100,                               // Onde desenhar na tela
        300, 300,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        80,                                   // Largura do recorte
        80,                                    // Altura do recorte
        850, 100,                               // Onde desenhar na tela
        300, 300,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        80,                                   // Largura do recorte
        80,                                    // Altura do recorte
        150, 400,                               // Onde desenhar na tela
        300, 300,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_scaled_bitmap(
        spriteInimigos,                     // A sprite sheet carregada
        0, 620,                           // Posição X e Y do quadro na imagem original
        80,                                   // Largura do recorte
        80,                                    // Altura do recorte
        850, 400,                               // Onde desenhar na tela
        300, 300,                          // Escala
        0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
    );

    al_draw_filled_rectangle(150, 320, 360, 410, yellow);

    //"Porta"
    if (!(*condicao))
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, yellow);
    else
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, black);


    if ((*inventarioCheio)) {
        desenhaTextoGrande(font, red, 640, 640, 2, "Inventario Cheio");
    }

    //animaInimigos(inimigos, spriteInimigos);
    exibeInventario(inimigosCapturados, spriteInimigos);
}