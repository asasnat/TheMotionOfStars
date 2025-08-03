#pragma once

// Defines an object in space, affected by Newtonian gravity.
typedef struct SpaceObject {
    float x, y;
    float vx, vy;
    float mass;
} SpaceObject;

SpaceObject* CreateSpaceObject(float x, float y, float vx, float vy, float mass);
void SpaceObject_UpdateVelocity(SpaceObject* obj);
void SpaceObject_UpdatePosition(SpaceObject* obj);
void DestroySpaceObject(SpaceObject* obj);
