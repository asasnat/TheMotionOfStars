#pragma once
struct SpaceObject;

typedef struct SpaceStation {
    struct SpaceObject* obj;
} SpaceStation;

SpaceStation* CreateSpaceStation(struct SpaceObject* obj);
void DestroySpaceStation(SpaceStation* station);
