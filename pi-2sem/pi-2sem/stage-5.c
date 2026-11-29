#include "stage-1.h"
#include "utils.h"
#include <string.h>


bool lendo5 = false;

void fase_5(Inimigo* inimigos[], ALLEGRO_FONT* font, bool* condicao, Player p1, ALLEGRO_BITMAP* image, bool* inventarioCheio, int lifebar, ALLEGRO_BITMAP* spriteInimigos, ALLEGRO_BITMAP* card, Porta* porta, char* inimigosCapturados, ALLEGRO_EVENT* event) {

    ALLEGRO_COLOR red = al_map_rgb(255, 0, 0);
    ALLEGRO_COLOR yellow = al_map_rgb(227, 176, 36);
    ALLEGRO_COLOR black = al_map_rgb(0, 0, 0);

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

    //interação com os livros
    //al_draw_filled_rectangle(850, 220, 1050, 410, yellow);
    //al_draw_filled_rectangle(p1.x - 45, p1.y + 47, p1.x + 40, p1.y - 44, yellow);



    //"Porta"
    if (!(*condicao))
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, yellow);
    else
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, black);


    if ((*inventarioCheio)) {
        desenhaTextoGrande(font, red, 640, 640, 2, "Inventario Cheio");
    }

    if (collide(p1.x - 45, p1.y + 47, p1.x + 40, p1.y - 44, 850, 220, 1050, 410)) {
        desenhaTextoGrande(font, red, p1.x + 50, p1.y - 60, 2, "Aperte E para Interagir");
    }

    al_draw_bitmap(image, p1.x - 50, p1.y - 50, 0);
    //exibe dica
    if (lendo5) {
        al_draw_scaled_bitmap(
            spriteInimigos,                     // A sprite sheet carregada
            60, 620,                           // Posição X e Y do quadro na imagem original
            100,                                   // Largura do recorte
            60,                                    // Altura do recorte
            100, -20,                               // Onde desenhar na tela
            1200, 700,                          // Escala
            0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
        );

        desenhaTextoGrande(font, black, 450, 160, 2, "Future (Will e Going To)");

        desenhaTextoGrande(font, black, 600, 260, 2, "As duas estruturas podem indicar acontecimentos futuros.");
        desenhaTextoGrande(font, black, 600, 360, 2, "   Estrutura          Aplicação           Exemplo");
        desenhaTextoGrande(font, black, 600, 460, 2, "      Will          Decisões e previsões       I will travel.");
        desenhaTextoGrande(font, black, 600, 560, 2, "      Going to      Planos e intenções    I am going to study.");

    }

    switch (event->type) {
    case ALLEGRO_EVENT_KEY_DOWN:
        if (event->keyboard.keycode == ALLEGRO_KEY_E) {
            if (collide(p1.x - 45, p1.y + 47, p1.x + 40, p1.y - 44, 850, 220, 1050, 410)) {
                lendo5 = true;
            }
        }


        if (event->keyboard.keycode == ALLEGRO_KEY_Q) {
            lendo5 = false;
        }
    }

    //animaInimigos(inimigos, spriteInimigos);
    //exibeInventario(inimigosCapturados, spriteInimigos);
}