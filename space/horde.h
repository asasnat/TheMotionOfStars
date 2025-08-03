#pragma once

struct SpaceObject;

typedef struct AlienHorde {
    struct SpaceObject* obj;
} AlienHorde;

AlienHorde* CreateAlienHorde(struct SpaceObject* obj);
void DestroyAlienHorde(AlienHorde* horde);
