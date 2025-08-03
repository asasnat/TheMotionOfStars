#pragma once
#include "stdbool.h"

struct SpaceObject;

typedef struct ShipControls {
    bool accel;
    bool left;
    bool right;
} ShipControls;

#define MAX_FUEL 100.f
#define FUEL_CONSUMPTION 0.07f
#define TURN_FUEL_CONSUMPTION 0.01f
#define SHIP_ACCEL 0.001f
#define SHIP_TURN (1.f * (3.141592653589793238462643383279502884F / 180)) // DEGTORAD

// defines the player-controlled ship
typedef struct Ship {
    struct SpaceObject* obj;
    float angle;
    float fuel;
    bool burn;
} Ship;

Ship* CreateShip(struct SpaceObject* obj);
void Ship_Update(Ship* ship);
void DestroyShip(Ship* ship);
