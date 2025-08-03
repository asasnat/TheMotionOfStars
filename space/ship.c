#include "ship.h"
#include "object.h"
#include <malloc.h>
#include <SDL3/SDL_stdinc.h>
#include "main.h"

Ship* CreateShip(struct SpaceObject* obj)
{
    Ship* ship = malloc(sizeof(Ship));
    ship->obj = obj;
    ship->angle = 0;
    ship->fuel = MAX_FUEL / 2;

    return ship;
}

void Ship_Update(Ship* ship)
{
    bool accel = ship_controls.accel;
    bool left = ship_controls.left;
    bool right = ship_controls.right;
    float angle = ship->angle;

    SpaceObject* obj = ship->obj;
    ship->fuel = SDL_clamp(ship->fuel, 0, MAX_FUEL);
    if (accel && ship->fuel > 0) {
        float x_accel = SDL_sinf(angle) * SHIP_ACCEL;
        float y_accel = -SDL_cosf(angle) * SHIP_ACCEL;
        obj->vx += x_accel;
        obj->vy += y_accel;
        ship->fuel -= FUEL_CONSUMPTION;
        ship->burn = true;
    }
    else {
        ship->burn = false;
    }

    if (left) ship->angle -= SHIP_TURN;
    if (right) ship->angle += SHIP_TURN;

    if (left ^ right) ship->fuel -= TURN_FUEL_CONSUMPTION;
}

void DestroyShip(Ship* ship)
{
    free(ship);
}
