#include "horde.h"
#include "object.h"
#include <malloc.h>

AlienHorde* CreateAlienHorde(struct SpaceObject* obj)
{
    AlienHorde* horde = malloc(sizeof(AlienHorde));
    horde->obj = obj;

    return horde;
}

void DestroyAlienHorde(AlienHorde* horde)
{
    free(horde);
}
