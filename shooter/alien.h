#pragma once
#include <stdbool.h>

#define ALIEN_SIZE 32
#define ALIEN_STEP (ALIEN_SIZE / 2)

typedef struct Alien {
    float x, y;
    bool step;
} Alien;

Alien* CreateAlien(float x, float y);
void DestroyAlien(Alien* alien);

#define ALIEN_ARMY_WIDTH 8
#define ALIEN_ARMY_HEIGHT 4
#define MAX_ALIEN_ARMY_COUNT (ALIEN_ARMY_WIDTH * ALIEN_ARMY_HEIGHT)
#define ARMY_STEP_COOLDOWN 32 // in frames
#define ARMY_KILL_SPEEDUP 1 // in frames
#define ARMY_MIN_STEP_COOLDOWN 1
#define ARMY_SHOOT_COOLDOWN 4 // in steps

typedef enum AlienArmyDirection {
    LEFT,
    RIGHT
} AlienArmyDirection;

typedef struct AlienArmy {
    Alien* aliens[MAX_ALIEN_ARMY_COUNT];
    Alien* leftmost, * rightmost, *bottommost;
    AlienArmyDirection dir;
    int step_timer;
    int step_cooldown;
    int shoot_timer;
} AlienArmy;

AlienArmy* CreateAlienArmy();
void AlienArmy_Update(AlienArmy* army);
void AlienArmy_UpdateExtremes(AlienArmy* army);
void DestroyAlienArmy(AlienArmy* army);
