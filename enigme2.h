#ifndef ENIGME2_H
#define ENIGME2_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

typedef struct {
    SDL_Texture *pieces[9];       
    SDL_Texture *win_img, *lose_img; 
    SDL_Rect pos_pieces[9];      
    SDL_Rect pos_correctes[9];   
    int piece_selectionnee;      
    int etat;                    // 0: en cours, 1: win, -1: lose
    Uint32 temps_debut;          
    Uint32 duree_max;            
    Mix_Music *bgm;              // هذي هي اللي ناقصة في الكود متاعك
} Enigme;

void init_enigme(Enigme *e, SDL_Renderer *renderer);
void generer_enigme(Enigme *e);
void check_enigme(Enigme *e);
void afficher_enigme(Enigme *e, SDL_Renderer *renderer);
void liberer_enigme(Enigme *e);

#endif
