#pragma once
#include <stdbool.h>
struct SpaceObject;
struct Ship;
struct ShipControls;
struct AlienHorde;
struct SpaceStation;

#define MAX_SPACEOBJECTS 16
#define MAX_HORDES 8
#define MAX_STATIONS 4

typedef struct Universe {
    struct SpaceObject* objects[MAX_SPACEOBJECTS];
    struct Ship* ship;
    struct AlienHorde* hordes[MAX_HORDES];
    struct SpaceStation* stations[MAX_STATIONS];
    int num_hordes;
} Universe;

Universe* CreateUniverse();
void Universe_Update(Universe* uni);
bool Universe_ShouldRefuel(Universe* uni);
bool Universe_ShouldStartBattle(Universe* uni, int* battling_horde);
bool Universe_ShouldDie(Universe* uni);
void DestroyUniverse(Universe* uni);
