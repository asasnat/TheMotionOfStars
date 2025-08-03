#include "explosion.h"
#include "main.h"
#include <SDL3/SDL_render.h>

struct {
    int timer;
    bool in_progress;
} explosion;

struct {
    float x, y;
    float vx, vy;
    SDL_Color colour;
} explosion_particles[MAX_EXPLOSION_PARTICLES];

void StartExplosion(float x, float y, int duration)
{
    explosion.timer = duration;
    explosion.in_progress = true;

    for (int i = 0; i < MAX_EXPLOSION_PARTICLES; i++) {
        explosion_particles[i].x = x;
        explosion_particles[i].y = y;
        explosion_particles[i].vx = SDL_randf() * 2 - 1;
        explosion_particles[i].vy = SDL_randf() * 2 - 1;
        explosion_particles[i].colour.r = SDL_rand(256);
        explosion_particles[i].colour.g = SDL_rand(256);
        explosion_particles[i].colour.b = SDL_rand(256);
    }
}

void UpdateExplosion()
{
    if (ExplosionOver()) return;
    --explosion.timer;
    if (explosion.timer <= 0) explosion.in_progress = false;

    for (int i = 0; i < MAX_EXPLOSION_PARTICLES; i++) {
        explosion_particles[i].x += explosion_particles[i].vx;
        explosion_particles[i].y += explosion_particles[i].vy;
    }
}

bool ExplosionOver()
{
    return !explosion.in_progress;
}

void DrawExplosion()
{
    if (ExplosionOver()) return;

    for (int i = 0; i < MAX_EXPLOSION_PARTICLES; i++) {
        SDL_SetRenderDrawColor(renderer, explosion_particles[i].colour.r, explosion_particles[i].colour.g, explosion_particles[i].colour.b, 255);
        SDL_RenderPoint(renderer, explosion_particles[i].x, explosion_particles[i].y);
    }
}
