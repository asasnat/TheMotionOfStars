#include "universe.h"
#include "object.h"
#include "ship.h"
#include "horde.h"
#include "hypotf.h"
#include "station.h"
#include "earth.h"
#include <malloc.h>
#include <memory.h>

Universe* CreateUniverse()
{
    Universe* uni = malloc(sizeof(Universe));
    memset(uni->objects, 0, MAX_SPACEOBJECTS * sizeof(SpaceObject*)); // set all objects array entries to null pointers
                                                                      // this lets us determine if a space object exists or not
                                                                      // by checking if it's a null pointer
    memset(uni->hordes, 0, MAX_HORDES * sizeof(AlienHorde*)); // same with the hordes
    memset(uni->stations, 0, MAX_STATIONS * sizeof(SpaceStation*)); // and the space stations

    uni->objects[0] = CreateSpaceObject(400, 450, -1.15f, 0, 10);
    uni->ship = CreateShip(uni->objects[0]);

    uni->objects[1] = CreateSpaceObject(200, 300, 0, -1.f, 100);
    uni->hordes[0] = CreateAlienHorde(uni->objects[1]);

    //uni->objects[2] = CreateSpaceObject(400, 200, 1.4f, 0, 50);
    //uni->stations[0] = CreateSpaceStation(uni->objects[2]);

    uni->objects[2] = CreateSpaceObject(445, 345, -1.60f, 1.60f, 100);
    uni->hordes[1] = CreateAlienHorde(uni->objects[2]);

    uni->objects[3] = CreateSpaceObject(400, 50, .9f, 0, 100);
    uni->hordes[2] = CreateAlienHorde(uni->objects[3]);

    uni->objects[4] = CreateSpaceObject(400, 380, -1.55f, 0, 50);
    uni->stations[0] = CreateSpaceStation(uni->objects[4]);

    uni->objects[5] = CreateSpaceObject(400, 550, -.9f, 0, 50);
    uni->stations[1] = CreateSpaceStation(uni->objects[5]);

    uni->num_hordes = 3;

    return uni;
}

bool Universe_ShouldRefuel(Universe* uni)
{
    if (uni->ship->fuel >= MAX_FUEL / 4 * 3) return false;

    for (int i = 0; i < MAX_STATIONS; i++) {
        SpaceStation* station = uni->stations[i];
        if (!station) continue;

        float relative_velocity_x = station->obj->vx - uni->ship->obj->vx;
        float relative_velocity_y = station->obj->vy - uni->ship->obj->vy;
        float relative_velocity = SO_hypotf(relative_velocity_x, relative_velocity_y);

        if (relative_velocity > .5f) {
            return false;
        }

        float dist_x = station->obj->x - uni->ship->obj->x;
        float dist_y = station->obj->y - uni->ship->obj->y;
        float distance = SO_hypotf(dist_x, dist_y);

        if (distance < 32) {
            return true;
        }
    }
    return false;
}

void Universe_Update(Universe* uni)
{
    for (int i = 0; i < MAX_SPACEOBJECTS; ++i) {
        SpaceObject* obj = uni->objects[i];
        if (!obj) continue;

        SpaceObject_UpdateVelocity(obj);
        SpaceObject_UpdatePosition(obj); // because the different space objects do not attract each other,
                                         // we can safely update velocity and position all at once
    }

    Ship_Update(uni->ship);

    for (int i = 0; i < MAX_STATIONS; i++) {
        SpaceStation* station = uni->stations[i];
        if (!station) continue;


    }
}

bool Universe_ShouldStartBattle(Universe* uni, int* battling_horde)
{
    for (int i = 0; i < MAX_HORDES; i++) {
        AlienHorde* horde = uni->hordes[i];
        if (!horde) continue;

        float relative_velocity_x = horde->obj->vx - uni->ship->obj->vx;
        float relative_velocity_y = horde->obj->vy - uni->ship->obj->vy;
        float relative_velocity = SO_hypotf(relative_velocity_x, relative_velocity_y);

        if (relative_velocity > 1.f) {
            return false;
        }

        float dist_x = horde->obj->x - uni->ship->obj->x;
        float dist_y = horde->obj->y - uni->ship->obj->y;
        float distance = SO_hypotf(dist_x, dist_y);

        if (distance < 8) {
            *battling_horde = i;
            return true;
        }
    }
    return false;
}

bool Universe_ShouldDie(Universe* uni)
{
    float ship_x = uni->ship->obj->x;
    float ship_y = uni->ship->obj->y;

    if (ship_x < 0) return true;
    if (ship_x >= 800) return true;
    if (ship_y < 0) return true;
    if (ship_y >= 600) return true;

    float dist_x = earthsX - ship_x;
    float dist_y = earthsY - ship_y;
    float distance = SO_hypotf(dist_x, dist_y);

    if (distance < earthsRadius) return true;
    return false;
}

void DestroyUniverse(Universe* uni)
{
    DestroyShip(uni->ship);

    for (int i = 0; i < MAX_SPACEOBJECTS; ++i) {
        SpaceObject* obj = uni->objects[i];

        if (!obj) continue;
        free(obj);
    }

    for (int i = 0; i < MAX_HORDES; i++) {
        AlienHorde* horde = uni->hordes[i];

        if (!horde) continue;
        free(horde);
    }

    for (int i = 0; i < MAX_STATIONS; i++) {
        SpaceStation* station = uni->stations[i];

        if (!station) continue;
        free(station);
    }

    free(uni);
}
