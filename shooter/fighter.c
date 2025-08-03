#include "fighter.h"
#include <malloc.h>
#include <SDL3/SDL_stdinc.h>
#include "main.h"

Fighter* CreateFighter()
{
    Fighter* fight = malloc(sizeof(Fighter));
    fight->shoot_timer = 0;
    fight->x = 400;
    fight->y = 500;

    return fight;
}


/// @return whether the player has fired a shot or not
bool Fighter_Update(Fighter* fight)
{
    if (fighter_controls.left) fight->x -= FIGHTER_SPEED;
    if (fighter_controls.right) fight->x += FIGHTER_SPEED;
    if (fighter_controls.up) fight->y -= FIGHTER_SPEED;
    if (fighter_controls.down) fight->y += FIGHTER_SPEED;

    // limit movement
    fight->x = SDL_clamp(fight->x, 32, 768);
    fight->y = SDL_clamp(fight->y, 482, 568);

    bool shoot = false;
    if (fighter_controls.fire) {
        if (fight->shoot_timer == 0) {
            // TODO: add code for firing a projectile
            shoot = true;
            fight->shoot_timer = FIGHTER_SHOOT_COOLDOWN;
        }
        else --fight->shoot_timer;
    }
    else {
        fight->shoot_timer = 0;
    }

    return shoot;
}

void DestroyFighter(Fighter* fight)
{
    free(fight);
}
