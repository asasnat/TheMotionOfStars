#pragma once
#include <SDL3/SDL_render.h>

extern SDL_Texture* ship_texture;
extern SDL_Texture* ship_burn_texture;
extern SDL_Texture* alien_texture;
extern SDL_Texture* alien_step_texture;
extern SDL_Texture* station_texture;
extern SDL_Texture* earth_texture;
extern SDL_Texture* life_texture;

void CreateTextures(SDL_Renderer* renderer);
