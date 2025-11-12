#include "main.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include <malloc.h>
#include <stdlib.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>
#endif

#include "space/object.h"
#include "space/universe.h"
#include "space/ship.h"
#include "shooter/fighter.h"
#include "space/earth.h"
#include "shooter/battleground.h"
#include "shooter/projectile.h"
#include "shooter/alien.h"
#include "space/horde.h"
#include "space/station.h"
#include "gfx/create_textures.h"
#include "gfx/explosion.h"
#include "sound.h"

ShipControls ship_controls = { .accel = false, .left = false, .right = false };
FighterControls fighter_controls = { .left = false, .right = false, .up = false, .down = false, .fire = false };
GameState gamestate = GAMESTATE_SPACE;
int battling_horde = 0;
int lives = MAX_LIVES;
Battleground* battle = NULL;
Universe* uni = NULL;

SDL_Window* window;
SDL_Renderer* renderer;

#define RADTODEG (180 / SDL_PI_F)
#define DEGTORAD (SDL_PI_F / 180)

const int minimum_frame_delta = 33; // minimum number of miliseconds that must pass between each frame
                                    // (rudimentary framerate cap)

ShipControls MakeShipControls(bool* keyboard)
{
    ShipControls ctrl = {
        .accel = keyboard[SDL_SCANCODE_UP],
        .left  = keyboard[SDL_SCANCODE_LEFT],
        .right = keyboard[SDL_SCANCODE_RIGHT]
    };
    return ctrl;
}

FighterControls MakeFighterControls(bool* keyboard)
{
    FighterControls ctrl = {
        .left  = keyboard[SDL_SCANCODE_LEFT],
        .right = keyboard[SDL_SCANCODE_RIGHT],
        .up    = keyboard[SDL_SCANCODE_UP],
        .down  = keyboard[SDL_SCANCODE_DOWN],
        .fire  = keyboard[SDL_SCANCODE_SPACE]
    };
    return ctrl;
}

void AlienShoot(float x, float y)
{
    if (!battle->aprojectile) battle->aprojectile = CreateAProjectile(x, y);
}

void DrawOrbitLine(Ship* ship, int steps, int step_skip)
{
    SDL_FPoint* points = malloc(steps * sizeof(SDL_FPoint));

    SpaceObject* ship_copy = CreateSpaceObject(ship->obj->x, ship->obj->y, ship->obj->vx, ship->obj->vy, ship->obj->mass);

    points[0].x = ship_copy->x;
    points[0].y = ship_copy->y;

    for (int i = 1; i < steps; i++) {
        for (int j = 0; j < step_skip; j++) {
            SpaceObject_UpdateVelocity(ship_copy);
            SpaceObject_UpdatePosition(ship_copy);
        }

        points[i].x = ship_copy->x;
        points[i].y = ship_copy->y;
    }

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderLines(renderer, points, steps);

    DestroySpaceObject(ship_copy);
    free(points);
}

const int ship_size = 32;
const int station_size = 32;
void DrawUniverse(Universe* uni)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_FRect earth_rect = {
        .x = earthsX - earthsRadius,
        .y = earthsY - earthsRadius,
        .w = earthsRadius * 2,
        .h = earthsRadius * 2
    };

    SDL_RenderTexture(renderer, earth_texture, NULL, &earth_rect);

    if (gamestate != GAMESTATE_SPACE_DEAD) {
        SDL_FRect ship_rect = {
            .x = uni->ship->obj->x - ship_size / 2,
            .y = uni->ship->obj->y - ship_size / 2,
            .w = ship_size,
            .h = ship_size
        };
        SDL_Texture* ship_render_texture = uni->ship->burn ? ship_burn_texture : ship_texture;
        SDL_RenderTextureRotated(renderer, ship_render_texture, NULL, &ship_rect, uni->ship->angle * RADTODEG, NULL, SDL_FLIP_NONE);
    }

    for (int i = 0; i < MAX_HORDES; i++) {
        AlienHorde* horde = uni->hordes[i];
        if (!horde) continue;

        SDL_FRect horde_rect = {
            .x = horde->obj->x - ALIEN_STEP,
            .y = horde->obj->y - ALIEN_STEP,
            .w = ALIEN_SIZE,
            .h = ALIEN_SIZE
        };
        SDL_RenderTexture(renderer, alien_texture, NULL, &horde_rect);
    }

    for (int i = 0; i < MAX_STATIONS; i++) {
        SpaceStation* station = uni->stations[i];
        if (!station) continue;

        SDL_FRect station_rect = {
            .x = station->obj->x - station_size / 2,
            .y = station->obj->y - station_size / 2,
            .w = station_size,
            .h = station_size
        };
        SDL_RenderTexture(renderer, station_texture, NULL, &station_rect);
    }

    DrawOrbitLine(uni->ship, 64, 16);
    
    float fuel = uni->ship->fuel;
    float fuel_fraction = fuel / MAX_FUEL;
    SDL_FRect fuel_gauge_rect = {
        .x = 0,
        .y = 600 - 8,
        .w = 800 * fuel_fraction,
        .h = 8
    };
    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
    SDL_RenderFillRect(renderer, &fuel_gauge_rect);
}

const int fighter_size = 64;
void DrawBattleground(Battleground* battle)
{
    if (gamestate != GAMESTATE_SHOOTER_DEAD) {
        SDL_FRect ship_rect = {
            .x = battle->fighter->x - fighter_size / 2,
            .y = battle->fighter->y - fighter_size / 2,
            .w = fighter_size,
            .h = fighter_size
        };
        SDL_RenderTexture(renderer, ship_burn_texture, NULL, &ship_rect);
    }

    for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
        Alien* a = battle->army->aliens[i];
        if (!a) continue;

        SDL_FRect alien_rect = {
            .x = a->x - ALIEN_STEP,
            .y = a->y - ALIEN_STEP,
            .w = ALIEN_SIZE,
            .h = ALIEN_SIZE
        };
        SDL_Texture* alien_render_texture = a->step ? alien_step_texture : alien_texture;
        SDL_RenderTexture(renderer, alien_render_texture, NULL, &alien_rect);
    }

    if (battle->pprojectile) {
        float x = battle->pprojectile->x;
        float y1 = battle->pprojectile->y;
        float y2 = battle->pprojectile->y + 24;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderLine(renderer, x, y1, x, y2);
    }

    if (battle->aprojectile) {
        float x = battle->aprojectile->x;
        float y1 = battle->aprojectile->y;
        float y2 = battle->aprojectile->y - 24;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderLine(renderer, x, y1, x, y2);
    }
}

#define LIVES_X 0
#define LIVES_Y 0
#define LIVES_MARGIN 8
#define LIVES_OFFSET (16 + LIVES_MARGIN)
void DrawLives()
{
    for (int i = 0; i < lives - 1; i++) {
        SDL_FRect rect = {
            .x = LIVES_OFFSET * i + LIVES_X,
            .y = LIVES_Y,
            .w = 16,
            .h = 16
        };

        SDL_RenderTexture(renderer, life_texture, NULL, &rect);
    }
}

void deinit()
{
    if (battle) DestroyBattleground(battle);
    if (uni) DestroyUniverse(uni);

    DeinitSound();

    if (ship_burn_texture) SDL_DestroyTexture(ship_burn_texture);
    if (earth_texture) SDL_DestroyTexture(earth_texture);
    if (station_texture) SDL_DestroyTexture(station_texture);
    if (alien_texture) SDL_DestroyTexture(alien_texture);
    if (alien_step_texture) SDL_DestroyTexture(alien_step_texture);
    if (ship_texture) SDL_DestroyTexture(ship_texture);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

Uint64 prev_time = 0;
bool running = false;
const bool* keyboard = NULL;
void loop()
{
    Uint64 current_time = SDL_GetTicks();
    float dt = (current_time - prev_time) / 1000.f;
    prev_time = current_time;

    SDL_Event e;
    while (SDL_PollEvent(&e)) switch (e.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        running = false;
        break;

    default:
    }

    ship_controls = MakeShipControls((bool*)keyboard);
    fighter_controls = MakeFighterControls((bool*)keyboard);
    switch (gamestate) {
    case GAMESTATE_SPACE:
        if (Universe_ShouldDie(uni)) {
            PlaySoundEffect(BOOMBOOM);
            StartExplosion(uni->ship->obj->x, uni->ship->obj->y, 120);
            gamestate = GAMESTATE_SPACE_DEAD;
            goto space_dead;
        }

        if (keyboard[SDL_SCANCODE_SPACE]) {
            Universe_Update(uni);
            Universe_Update(uni);
            Universe_Update(uni);
            Universe_Update(uni);
        }
        else {
            Universe_Update(uni);
        }

        if (Universe_ShouldStartBattle(uni, &battling_horde)) { // NOTE: there may be a || true there, this will lock you into battle mode
            battle = CreateBattleground();
            gamestate = GAMESTATE_SHOOTER;
            goto skip_tick;
        }
        else if (Universe_ShouldRefuel(uni)) {
            PlaySoundEffect(REFUEL);
            uni->ship->fuel = MAX_FUEL;
        }
        break;

    case GAMESTATE_SHOOTER:
        Battleground_Update(battle);
        if (gamestate == GAMESTATE_SHOOTER_DEAD) {
            StartExplosion(battle->fighter->x, battle->fighter->y, 120);
            break;
        }

        if (battle->alien_count <= 0 && ExplosionOver()) {
            DestroyBattleground(battle);
            battle = NULL;
            gamestate = GAMESTATE_SPACE;
            DestroyAlienHorde(uni->hordes[battling_horde]);
            uni->hordes[battling_horde] = NULL;
            --uni->num_hordes;
            goto skip_tick;
        }
        break;

    case GAMESTATE_SPACE_DEAD:
    space_dead:
        if (ExplosionOver()) {
            --lives;
            uni->ship->obj->x = 400;
            uni->ship->obj->y = 32;
            uni->ship->obj->vx = 0.57f;
            uni->ship->obj->vy = 0;
            uni->ship->fuel = MAX_FUEL / 2;
            gamestate = GAMESTATE_SPACE;
        }
        break;

    case GAMESTATE_SHOOTER_DEAD:
        if (ExplosionOver()) {
            --lives;
            gamestate = GAMESTATE_SHOOTER;
        }
        break;

    default:
    }

    if (gamestate != GAMESTATE_SHOOTER_DEAD && ExplosionOver()) {
        if (uni->num_hordes <= 0) {
#ifndef __EMSCRIPTEN__
            running = false;
#endif
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Good Job!!!", "You Saved Amsterdam!!!!!!!", window);

#if 0
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderDebugText(renderer, 0, 0, "Good Job!!! You Saved Amsterdam!!!!!!! Press space to continue");
            SDL_RenderPresent(renderer);
            SDL_Delay(1000);
#endif

#ifdef __EMSCRIPTEN__
            if (uni) DestroyUniverse(uni);
            if (battle) DestroyBattleground(battle);

            gamestate = GAMESTATE_SPACE;
            uni = CreateUniverse();
            lives = MAX_LIVES;
#endif

            goto skip_tick;
        }
        if (lives <= 0) {
#ifndef __EMSCRIPTEN__
            running = false;
#endif
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Game Over!", "Earth is Doomed!!!", window);

#if 0
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderDebugText(renderer, 0, 0, "Game Over! Earth is Doomed!!! Press space to continue");
            SDL_RenderPresent(renderer);
            SDL_Delay(1000);
#endif

#ifdef __EMSCRIPTEN__
            if (uni) DestroyUniverse(uni);
            if (battle) DestroyBattleground(battle);

            gamestate = GAMESTATE_SPACE;
            uni = CreateUniverse();
            lives = MAX_LIVES;
#endif

            goto skip_tick;
        }
    }



    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    switch (gamestate) {
    case GAMESTATE_SPACE:
        DrawUniverse(uni);
        break;

    case GAMESTATE_SHOOTER:
        DrawBattleground(battle);
        break;

    case GAMESTATE_SPACE_DEAD:
        DrawUniverse(uni);
        break;

    case GAMESTATE_SHOOTER_DEAD:
        DrawBattleground(battle);
        break;

    default:
    }

    DrawLives();

    DrawExplosion();
    UpdateExplosion();

    SDL_RenderPresent(renderer);

skip_tick:
    // framerate cap
//#ifndef __EMSCRIPTEN__
    if (dt < minimum_frame_delta) SDL_Delay(minimum_frame_delta - dt);
//#endif    
    if (!running) {
#ifdef __EMSCRIPTEN__
        emscripten_cancel_main_loop();
#endif
        deinit();
    }
}

int main(int argc, char** argv)
{
    SDL_srand(1);
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) return 1;

    running = true;
    if (!SDL_CreateWindowAndRenderer("The Motion of Stars", 800, 600, 0, &window, &renderer)) {
        SDL_Quit();
        return 2;
    }

    InitSound();

    CreateTextures(renderer);

    uni = CreateUniverse();
    //battle = CreateBattleground();
    
    keyboard = SDL_GetKeyboardState(NULL);

    prev_time = SDL_GetTicks();
#ifndef __EMSCRIPTEN__
    while (running) {
        loop();
    }
#else

    emscripten_set_main_loop(loop, 0, false);
    //emscripten_set_main_loop_timing(EM_TIMING_SETTIMEOUT, minimum_frame_delta);
#endif
init_failure:
    
    return 0;
}
