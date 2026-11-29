
#include "stage-1.h"
#include "utils.h"
#include <string.h>

void fase_4(Inimigo* inimigos[], ALLEGRO_FONT* font, bool* condicao, Player p1, ALLEGRO_BITMAP* image, bool* inventarioCheio, int lifebar, ALLEGRO_BITMAP* spriteInimigos, ALLEGRO_BITMAP* card, Porta* porta, char* inimigosCapturados, ALLEGRO_EVENT* event) {

    ALLEGRO_COLOR red = al_map_rgb(255, 0, 0);
    ALLEGRO_COLOR blue = al_map_rgb(0, 0, 255);
    ALLEGRO_COLOR yellow = al_map_rgb(227, 176, 36);
    ALLEGRO_COLOR green = al_map_rgba(22, 255, 20, 100);
    ALLEGRO_COLOR black = al_map_rgb(0, 0, 0);

    //colisão interação com a porta
    al_draw_rectangle(900, 200, 1200, 690, green, 5);

    //"Porta"
    if (!(*condicao))
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, yellow);
    else
        al_draw_filled_rectangle(porta->x1, porta->y1, porta->x2, porta->y2, black);


    //card com a pergunta do puzzle de ingles
    if (collide(p1.x - 45, p1.y + 47, p1.x + 40, p1.y - 44, 900, 200, 1280, 720))
        desenhaCard(card, font, "Puzzle de Ingles", "She _____ to school every day", "", "Aperte E para responder");
    else
        desenhaCard(card, font, "Puzzle de Ingles", "She _____ to school every day", "Capture as letras certas", "e aperte E na area verde");



    if ((*inventarioCheio)) {
        desenhaTextoGrande(font, red, 640, 640, 2, "Inventario Cheio");
    }

    animaInimigos(inimigos, spriteInimigos);
    exibeInventario(inimigosCapturados, spriteInimigos);
    al_draw_bitmap(image, p1.x - 50, p1.y - 50, 0);


}