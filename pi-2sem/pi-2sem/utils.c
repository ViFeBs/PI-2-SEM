#include "utils.h"

//funções
float calcula_distancia(float dx, float dy) {
    return sqrt((dx * dx) + (dy * dy));
}

void trajetoria_tiro(float y_cursor, float x_cursor,
    float y_bullet, float x_bullet, Bullet* b) {

    float dx = x_cursor - x_bullet;
    float dy = y_cursor - y_bullet;

    float d = calcula_distancia(dx, dy);

    if (d > 0) {
        (*b).dx = dx / d;
        (*b).dy = dy / d;
        (*b).estado = 1;
    }
}

void mostraInimigos(char* arr) {
    int i;
    for (i = 0; i < 5; i++)
        printf("%c", arr[i]);

}


void getInimigos(Inimigo inimigo, char* inimigosCapturados, int* contador, bool* inventarioCheio) {
    //printf("%c", inimigo);
    int i;
    for (i = 0; i < 5; i++) {
        if (inimigosCapturados[i] == 0) {
            inimigosCapturados[i] = inimigo.letra;
            (*contador)++;
            break;
        }
    }
    if (*contador == 5)
        *inventarioCheio = true;
    mostraInimigos(inimigosCapturados);
}

//função de colisão
bool collide(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2)
{
    if (ax1 > bx2) return false;
    if (ax2 < bx1) return false;
    if (ay1 > by2) return false;
    if (ay2 < by1) return false;

    return true;
}





bool verificaColisao(Inimigo* arr[], Inimigo i1, int qtd, int pos) {
    for (int i = 0; qtd > i; i++) {
        if (pos == i) continue;
        if ((*arr[i]).vida <= 0) continue;
        if (collide(i1.x - 40, i1.y - 40, i1.x + 40, i1.y + 40, (*arr[i]).x - 40, (*arr[i]).y - 40, (*arr[i]).x + 40, (*arr[i]).y + 40)) {
            return true;
        }
    }

    return false;
}

Inimigo moveInimigos(Inimigo i, Player p1, float v, Inimigo* arr[], int qtd, int pos) {
    if (i.vida > 0 && i.invuneravel == false) {
        float enemyX = 0;
        float enemyY = 0;
        enemyX = p1.x - i.x;
        enemyY = p1.y - i.y;
        float angulo = atan2(enemyY, enemyX);
        //se o inimigo ja esta grudado em outro, deixa ele andar para conseguir se soltar
        bool jaGrudado = verificaColisao(arr, i, qtd, pos);

        Inimigo teste = i;
        teste.x = i.x + cos(angulo) * v;
        if (jaGrudado || !verificaColisao(arr, teste, qtd, pos))
            i.x = teste.x;

        teste = i;
        teste.y = i.y + sin(angulo) * v;
        if (jaGrudado || !verificaColisao(arr, teste, qtd, pos))
            i.y = teste.y;

        return i;
    }
    return i;
}

void exibeInventario(char* inimigos, ALLEGRO_BITMAP* spritesInimigo) {
    //x 280 posicao inial do alfabeto
    //y 25 começa o alfabeto
    float src_x = 0;
    float src_y = 600;

    float destX = 40;
    float destY = 70;

    for (int i = 0; i < 5; i++) {
        char c = inimigos[i];
        if (c >= 'A' && c <= 'Z') {

            int indice = c - 'A';              // A=0, B=1, ... Z=25
            src_x = (indice * 14);
            al_draw_scaled_bitmap(
                spritesInimigo,                     // A sprite sheet carregada
                src_x, src_y,                       // Posição X e Y do quadro na imagem original
                14,                                 // Largura do recorte
                20,                                 // Altura do recorte
                destX, destY,                       // Onde desenhar na tela
                14 * 3.0, 20 * 3.0,                 // Escala
                0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
            );
        }
        destX += 14 * 3.0;                      // avança para a próxima letra (espaços também avançam)
    }
}

void verificaAtaque(Inimigo* arr[], Player* p1) {
    for (int i = 0; i < 5; i++) {
        if ((*arr[i]).invuneravel) break;
        if ((*arr[i]).vida <= 0) continue;
        if (collide((*p1).x - 40, (*p1).y - 40, (*p1).x + 40, (*p1).y + 40, (*arr[i]).x - 40, (*arr[i]).y - 40, (*arr[i]).x + 40, (*arr[i]).y + 40)) {
            (*p1).life--;
        }
    }
}

void resetaInimigos(Inimigo* i1, Inimigo* i2, Inimigo* i3, Inimigo* i4, Inimigo* i5) {
    (*i1).x = 150;
    (*i1).y = 120;
    (*i1).vida = 100;

    (*i2).x = 260;
    (*i2).y = 120;
    (*i2).vida = 100;

    (*i3).x = 370;
    (*i3).y = 120;
    (*i3).vida = 100;

    (*i4).x = 480;
    (*i4).y = 120;
    (*i4).vida = 100;


    (*i5).x = 590;
    (*i5).y = 120;
    (*i5).vida = 100;

}

void limpaInventario(ALLEGRO_BITMAP* spritesInimigo, char* inimigosCapturados, bool* inventarioCheio, int* contador) {
    for (int i = 0; i < 5; i++) {
        inimigosCapturados[i] = 0;
    }
    *inventarioCheio = false;
    *contador = 0;

    exibeInventario(inimigosCapturados, spritesInimigo);
}

void animaInimigos(Inimigo* arr[], ALLEGRO_BITMAP* spritesInimigo) {

    int frame = (int)(al_get_time() / 0.5) % 2;
    for (int i = 0; i < 5; i++) {
        if ((*arr[i]).vida <= 0) continue;
        char letra = arr[i]->letra;
        float src_x, src_y;

        src_y = 580;
        src_x = (letra - 'A') * 28;

        al_draw_scaled_bitmap(
            spritesInimigo,                           // A sprite sheet carregada
            src_x + frame * 14, src_y,          // Posição X e Y do quadro na imagem original
            14,                                 // Largura do recorte
            20,                                 // Altura do recorte
            (*arr[i]).x - 40, (*arr[i]).y - 50, // Onde desenhar na tela
            14 * 5.0, 20 * 5.0,                 // escala                   
            0                                   // Flags (ex: ALLEGRO_FLIP_HORIZONTAL)
        );
    }
}

void reviveInimigos(char* inimigosPrioridade, Inimigo* arr[], int qtd) {
    for (int i = 0; i < qtd; i++) {
        for (int j = 0; j < 2; j++) {
            if (arr[i]->letra != inimigosPrioridade[j]) continue;
            if (arr[i]->vida <= 0) {
                arr[i]->vida = 100;
            }
        }
    }
}

//função checkar puzzle
//confere as letras do inventario com as letras da resposta (inimigosPrioridade)
//contador: quantas letras a resposta tem | iventario: quantas letras o jogador capturou
//cada letra da resposta so pode ser usada uma vez (assim "DD" nao vale como "DO")
//letra errada ou repetida: sai do inventario, libera a vaga e conta 1 erro
bool checkarInimigos(Inimigo* arr[], char* inimigosCapturados, char* inimigosPrioridade, int* contador, int* iventario, bool* inventarioCheio, int* erros) {
    int letrasCertas = 0;
    bool usada[5] = { false, false, false, false, false };  //letras da resposta ja encontradas

    //os dois arrays tem 5 posicoes (veja main.c). Nao use sizeof aqui:
    //dentro da funcao eles sao ponteiros e sizeof daria 8
    for (int i = 0; i < 5; i++) {
        if (inimigosCapturados[i] == 0)
            continue;   //vaga vazia

        bool achou = false;
        for (int j = 0; j < 5; j++) {
            if (!usada[j] && inimigosPrioridade[j] != 0 && inimigosCapturados[i] == inimigosPrioridade[j]) {
                usada[j] = true;
                achou = true;
                letrasCertas++;
                break;
            }
        }

        if (!achou) {
            //letra errada ou repetida: tira do inventario e libera a vaga
            inimigosCapturados[i] = 0;
            (*iventario)--;
            *inventarioCheio = false;
            (*erros)++;
        }
    }

    return letrasCertas == (*contador);
}

void checkaPorta(Player* p1, Porta* p,int* fase, bool* faseiniciada) {
    if (collide(p1->x - 40, p1->y - 40, p1->x + 40, p1->y + 40, p->x1, p->y1, p->x2, p->y2)) {
        (*fase) = p->destino;
        p1->x = 50;
        p1->y = 500;
        (*faseiniciada) = false;
    }
}

//desenha um texto maior que o normal (a fonte do allegro tem so 8 pixels de altura)
//usa uma "transformacao" de escala: o allegro desenha o texto ja ampliado, direto na tela
//(antes era criada e destruida uma imagem nova a cada texto, o que deixava o jogo lento)
//centroX: o meio do texto | escala: 2 = dobro do tamanho, 3 = triplo...
void desenhaTextoGrande(ALLEGRO_FONT* font, ALLEGRO_COLOR cor, float centroX, float y, float escala, const char* texto) {
    int largura = al_get_text_width(font, texto);
    if (largura <= 0)
        return;

    //guarda a transformacao atual para restaurar depois
    ALLEGRO_TRANSFORM antiga;
    al_copy_transform(&antiga, al_get_current_transform());

    //amplia e posiciona: o texto comeca em (centroX - metade da largura ampliada, y)
    ALLEGRO_TRANSFORM t;
    al_identity_transform(&t);
    al_scale_transform(&t, escala, escala);
    al_translate_transform(&t, centroX - (largura * escala) / 2, y);
    al_compose_transform(&t, &antiga);
    al_use_transform(&t);

    al_draw_text(font, cor, 0, 0, 0, texto);

    al_use_transform(&antiga);
}

//desenha o card das perguntas no topo da tela (serve para qualquer puzzle)
//titulo: aparece em vermelho escuro (ex: "Puzzle de Ingles")
//linha1, linha2 e linha3: o texto (use "" se nao precisar de alguma linha)
//cada linha cabe ate uns 36 letras
void desenhaCard(ALLEGRO_BITMAP* card, ALLEGRO_FONT* font, const char* titulo, const char* linha1, const char* linha2, const char* linha3) {
    ALLEGRO_COLOR black = al_map_rgb(0, 0, 0);
    ALLEGRO_COLOR darkred = al_map_rgb(150, 2, 2);
    ALLEGRO_COLOR gray = al_map_rgb(90, 70, 50);

    //o card tem 640x160 e fica centralizado no topo da tela
    float x = 320;
    float y = 6;

    if (card != NULL)
        al_draw_bitmap(card, x, y, 0);
    else //se nao achar o card.png, desenha um retangulo no lugar para o jogo nao quebrar
        al_draw_filled_rectangle(x, y, x + 640, y + 160, al_map_rgb(244, 232, 200));

    desenhaTextoGrande(font, darkred, 640, y + 34, 2, titulo);
    desenhaTextoGrande(font, black, 640, y + 60, 2, linha1);
    desenhaTextoGrande(font, black, 640, y + 84, 2, linha2);
    desenhaTextoGrande(font, gray, 640, y + 112, 2, linha3);
}

void animaJogador(Player* p, ALLEGRO_BITMAP* sprites) {
    const int TOTAL_FRAMES = 4;
    const int LARGURA_FRAME = 60;
    const int ALTURA_FRAME = 70;
    const int INICIO_X = 25;
    const int INICIO_Y = 700;
    const int TICKS_POR_FRAME = 8;
    //o frame e calculado pelo relogio (al_get_time), e nao contando chamadas:
    //esta funcao roda a cada evento (mouse, teclado...), entao contar chamadas
    //fazia a animacao acelerar quando o mouse se mexia
    //(TICKS_POR_FRAME / 60.0 = quantos segundos cada frame fica na tela)
    p->frameAtual = (int)(al_get_time() / (TICKS_POR_FRAME / 60.0)) % TOTAL_FRAMES;
    al_draw_scaled_bitmap(
        sprites,
        INICIO_X + p->frameAtual * LARGURA_FRAME, INICIO_Y,   // o X muda por frame
        LARGURA_FRAME, ALTURA_FRAME,
        p->x - 45, p->y - 40,
        100, 100,
        0
    );
}


