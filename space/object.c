#include "object.h"
#include "earth.h"
#include "hypotf.h"

#include <SDL3/SDL_stdinc.h>
#include <malloc.h>

SpaceObject* CreateSpaceObject(float x, float y, float vx, float vy, float mass)
{
    SpaceObject* obj = malloc(sizeof(SpaceObject));
    obj->x = x;
    obj->y = y;
    obj->vx = vx;
    obj->vy = vy;
    obj->mass = mass;

    return obj;
}

void SpaceObject_UpdateVelocity(SpaceObject* obj)
{
    float distance = SO_hypotf(obj->x - earthsX, obj->y - earthsY);
    float square_distance = distance * distance;

    float forceX = -(obj->x - earthsX) / distance;
    float forceY = -(obj->y - earthsY) / distance;

    forceX = forceX * G * earthsMass / square_distance; // we do not need to multiply by obj->mass,
                                                        // because the division in later steps of the process cancels that out
    forceY = forceY * G * earthsMass / square_distance;

    float accelX = forceX;
    float accelY = forceY;

    obj->vx += accelX;
    obj->vy += accelY;
}

void SpaceObject_UpdatePosition(SpaceObject* obj)
{
    obj->x += obj->vx;
    obj->y += obj->vy;
}

void DestroySpaceObject(SpaceObject* obj)
{
    free(obj);
}
