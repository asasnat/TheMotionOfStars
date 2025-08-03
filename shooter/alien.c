#include "alien.h"
#include "main.h"
#include "gfx/explosion.h"
#include "battleground.h"
#include "sound.h"
#include <malloc.h>
#include <SDL3/SDL_stdinc.h>

Alien* CreateAlien(float x, float y)
{
    static bool step = false;

    Alien* alien = malloc(sizeof(Alien));
    alien->x = x;
    alien->y = y;
    alien->step = step;
    step = !step;

    return alien;
}

void Alien_MoveLeft(Alien* alien)
{
    alien->x -= ALIEN_STEP;
    alien->step = !alien->step;
}

void Alien_MoveRight(Alien* alien)
{
    alien->x += ALIEN_STEP;
    alien->step = !alien->step;
}

void Alien_MoveDown(Alien* alien)
{
    alien->y += ALIEN_STEP;
}

void DestroyAlien(Alien* alien)
{
    free(alien);
}

#define ALIEN_PLACEMENT_MARGIN 32
#define ALIEN_OFFSET (ALIEN_SIZE + ALIEN_PLACEMENT_MARGIN)

void AlienArmy_UpdateExtremes(AlienArmy* army)
{
    army->leftmost = NULL;
    army->rightmost = NULL;

    int current_leftmost_x = __INT_MAX__;
    int current_rightmost_x = -1;
    int current_bottommost_y = -1;

    // find leftmost
    for (int j = 0; j < ALIEN_ARMY_HEIGHT; j++)
        for (int i = 0; i < ALIEN_ARMY_WIDTH; i++) {
            Alien* a = army->aliens[j * ALIEN_ARMY_WIDTH + i];
            if (i < current_leftmost_x && a) {
                army->leftmost = a;
                current_leftmost_x = i;
            }
        }

    // find rightmost
    for (int j = 0; j < ALIEN_ARMY_HEIGHT; j++)
        for (int i = 0; i < ALIEN_ARMY_WIDTH; i++) {
            Alien* a = army->aliens[j * ALIEN_ARMY_WIDTH + i];
            if (i > current_rightmost_x && a) {
                army->rightmost = a;
                current_rightmost_x = i;
            }
        }

    // find bottommost
    for (int j = 0; j < ALIEN_ARMY_HEIGHT; j++)
        for (int i = 0; i < ALIEN_ARMY_WIDTH; i++) {
            Alien* a = army->aliens[j * ALIEN_ARMY_WIDTH + i];
            if (j > current_bottommost_y && a) {
                army->bottommost = a;
                current_bottommost_y = j;
            }
        }
}

AlienArmy* CreateAlienArmy()
{
    AlienArmy* army = malloc(sizeof(AlienArmy));

    for (int j = 0; j < ALIEN_ARMY_HEIGHT; j++)
        for (int i = 0; i < ALIEN_ARMY_WIDTH; i++) {
            army->aliens[j * ALIEN_ARMY_WIDTH + i] = CreateAlien(i * ALIEN_OFFSET + ALIEN_SIZE, j * ALIEN_OFFSET + ALIEN_SIZE);
        }

    army->step_cooldown = ARMY_STEP_COOLDOWN;
    army->step_timer = ARMY_STEP_COOLDOWN;
    army->dir = RIGHT;
    army->shoot_timer = ARMY_SHOOT_COOLDOWN;

    AlienArmy_UpdateExtremes(army);

    return army;
}

#define ARMY_LEFTMOST_EDGE ALIEN_STEP
#define ARMY_RIGHTMOST_EDGE (800 - ALIEN_STEP)

void AlienArmy_AttemptShoot(AlienArmy* army)
{
    if (SDL_rand(5) != 0) return;
    

    for (int i = 0; i < 10; i++) {
        int the_one_who_fired = SDL_rand(MAX_ALIEN_ARMY_COUNT);
        Alien* a = army->aliens[the_one_who_fired];
        if (a) {
            PlaySoundEffect(SHOOT);
            AlienShoot(a->x, a->y);
            army->shoot_timer = ARMY_SHOOT_COOLDOWN;
            break;
        }
    }
}

void AlienArmy_Update(AlienArmy* army)
{
    if (army->step_timer <= 0) {
        army->step_timer = army->step_cooldown;
    }
    else {
        --army->step_timer;
        return;
    }

    if (army->shoot_timer <= 0) {
        AlienArmy_AttemptShoot(army);
    }
    else {
        --army->shoot_timer;
    }

    switch (army->dir) {
    case LEFT:
        for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
            Alien* a = army->aliens[i];
            if (a) Alien_MoveLeft(a);
        }

        if (army->leftmost->x <= ARMY_LEFTMOST_EDGE) {
            for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
                Alien* a = army->aliens[i];
                if (a) Alien_MoveDown(a);
            }
            army->dir = RIGHT;
        }
        break;

    case RIGHT:
        for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
            Alien* a = army->aliens[i];
            if (a) Alien_MoveRight(a);
        }

        if (army->rightmost->x >= ARMY_RIGHTMOST_EDGE) {
            for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
                Alien* a = army->aliens[i];
                if (a) Alien_MoveDown(a);
            }
            army->dir = LEFT;
        }
        break;

    default:
    }

    if (army->bottommost->y > 432) {
        PlaySoundEffect(BOOMBOOM);
        gamestate = GAMESTATE_SHOOTER_DEAD;
        lives = 0;
    }
}

void DestroyAlienArmy(AlienArmy* army)
{
    for (int i = 0; i < MAX_ALIEN_ARMY_COUNT; i++) {
        Alien* a = army->aliens[i];
        if (a) DestroyAlien(a);
    }
    free(army);
}
