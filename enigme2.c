#include "enigme2.h"
#include <time.h>
#include <stdlib.h>

// دالة نزع الخلفية البيضاء
SDL_Texture* load_texture_transparent(const char* path, SDL_Renderer* ren) {
    SDL_Surface* surface = IMG_Load(path);
    if (!surface) return NULL;
    Uint32 colorkey = SDL_MapRGB(surface->format, 255, 255, 255);
    SDL_SetColorKey(surface, SDL_TRUE, colorkey);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(ren, surface);
    SDL_FreeSurface(surface);
    return texture;
}

void init_enigme(Enigme *e, SDL_Renderer *renderer) {
    char filename[50];
    int k = 0;
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            sprintf(filename, "piece_%d_%d.jpg", i, j); 
            e->pieces[k] = IMG_LoadTexture(renderer, filename);
            e->pos_correctes[k].x = (j - 1) * 150 + 175; 
            e->pos_correctes[k].y = (i - 1) * 150 + 75;
            e->pos_correctes[k].w = 150;
            e->pos_correctes[k].h = 150;
            e->pos_pieces[k] = e->pos_correctes[k];
            k++;
        }
    }
    
    e->win_img = load_texture_transparent("you win.jpg", renderer);
    e->lose_img = load_texture_transparent("you lose.jpg", renderer);

    // تخديم الموسيقى bgmusic.mp3
    e->bgm = Mix_LoadMUS("bgmusic.mp3");
    if (e->bgm != NULL) {
        Mix_PlayMusic(e->bgm, -1);
    }

    e->etat = 0;
    e->piece_selectionnee = -1;
    e->duree_max = 40000; // 40 ثانية
    generer_enigme(e);
}

void generer_enigme(Enigme *e) {
    srand(time(NULL));
    int indices[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    for (int i = 0; i < 9; i++) {
        int j = rand() % 9;
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
    for (int i = 0; i < 9; i++) e->pos_pieces[i] = e->pos_correctes[i];
    for (int i = 0; i < 3; i++) {
        int idx = indices[i];
        e->pos_pieces[idx].x = (rand() % 120) + 20; 
        e->pos_pieces[idx].y = i * 160 + 50;
    }
    e->temps_debut = SDL_GetTicks();
}

void check_enigme(Enigme *e) {
    if (e->etat != 0) return; 
    Uint32 temps_actuel = SDL_GetTicks();
    if (temps_actuel - e->temps_debut >= e->duree_max) {
        int correct_count = 0;
        for (int i = 0; i < 9; i++) {
            if (abs(e->pos_pieces[i].x - e->pos_correctes[i].x) < 30 &&
                abs(e->pos_pieces[i].y - e->pos_correctes[i].y) < 30) {
                correct_count++;
            }
        }
        if (correct_count == 9) e->etat = 1;
        else e->etat = -1;
    }
}

void afficher_enigme(Enigme *e, SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    for(int i=0; i<9; i++) SDL_RenderFillRect(renderer, &e->pos_correctes[i]);

    for (int i = 0; i < 9; i++) {
        if (e->pieces[i]) SDL_RenderCopy(renderer, e->pieces[i], NULL, &e->pos_pieces[i]);
    }

    if (e->etat == 0) {
        Uint32 temps_ecoule = SDL_GetTicks() - e->temps_debut;
        Uint32 reste = (e->duree_max > temps_ecoule) ? (e->duree_max - temps_ecoule) : 0;
        int bar_w = (reste * 300) / e->duree_max;
        SDL_Rect bar = {250, 20, bar_w, 15};
        // يولي أحمر في آخر 10 ثواني
        if (reste <= 10000) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        else SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &bar);
    }

    SDL_Rect res_rect = {250, 250, 300, 100}; 
    if (e->etat == 1 && e->win_img) SDL_RenderCopy(renderer, e->win_img, NULL, &res_rect);
    if (e->etat == -1 && e->lose_img) SDL_RenderCopy(renderer, e->lose_img, NULL, &res_rect);
}

void liberer_enigme(Enigme *e) {
    for (int i = 0; i < 9; i++) if (e->pieces[i]) SDL_DestroyTexture(e->pieces[i]);
    if (e->win_img) SDL_DestroyTexture(e->win_img);
    if (e->lose_img) SDL_DestroyTexture(e->lose_img);
    if (e->bgm) Mix_FreeMusic(e->bgm);
}
