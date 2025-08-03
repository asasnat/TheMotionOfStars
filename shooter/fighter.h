#pragma once
#include <stdbool.h>

typedef struct FighterControls {
    bool left;
    bool right;
    bool up;
    bool down;
    bool fire;
} FighterControls;

#define FIGHTER_SPEED 7.5f
#define FIGHTER_SIZE 64
#define FIGHTER_SHOOT_COOLDOWN 10 // in frames

typedef struct Fighter {
    float x, y;
    int shoot_timer;
} Fighter;

Fighter* CreateFighter();
bool Fighter_Update(Fighter* fight);
void DestroyFighter(Fighter* fight);
