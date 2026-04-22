#include "enigme2.h"

int main(int argc, char* argv[]) {
    // Initialize SDL and SDL_mixer
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) return -1;
    
    // حل الـ Mixer مع دعم الـ MP3
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) return -1;

    SDL_Window *win = SDL_CreateWindow("Matrix Puzzle", 100, 100, 800, 600, 0);
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    // تحميل صوت الـ Hover (hover.wav)
    Mix_Chunk *hover_sound = Mix_LoadWAV("hover.wav");

    Enigme e;
    init_enigme(&e, ren);

    int running = 1;
    SDL_Event ev;
    while (running) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = 0;
            
            if (e.etat == 0) {
                if (ev.type == SDL_MOUSEBUTTONDOWN) {
                    for (int i = 0; i < 9; i++) {
                        if (ev.button.x >= e.pos_pieces[i].x && ev.button.x <= e.pos_pieces[i].x + 150 &&
                            ev.button.y >= e.pos_pieces[i].y && ev.button.y <= e.pos_pieces[i].y + 150) {
                            
                            e.piece_selectionnee = i;
                            // تخديم الصوت كي تنزل على قطعة
                            if (hover_sound) Mix_PlayChannel(-1, hover_sound, 0); 
                            break;
                        }
                    }
                }
                if (ev.type == SDL_MOUSEBUTTONUP) e.piece_selectionnee = -1;
                if (ev.type == SDL_MOUSEMOTION && e.piece_selectionnee != -1) {
                    e.pos_pieces[e.piece_selectionnee].x += ev.motion.xrel;
                    e.pos_pieces[e.piece_selectionnee].y += ev.motion.yrel;
                }
            }
        }

        check_enigme(&e);
        SDL_SetRenderDrawColor(ren, 10, 10, 15, 255);
        SDL_RenderClear(ren);
        afficher_enigme(&e, ren);
        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    if (hover_sound) Mix_FreeChunk(hover_sound);
    liberer_enigme(&e);
    Mix_CloseAudio();
    SDL_DestroyRenderer(ren); SDL_DestroyWindow(win); SDL_Quit();
    return 0;
}
