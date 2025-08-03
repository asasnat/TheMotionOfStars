#include "station.h"
#include "object.h"
#include <malloc.h>

SpaceStation* CreateSpaceStation(struct SpaceObject* obj)
{
    SpaceStation* station = malloc(sizeof(SpaceStation));
    station->obj = obj;

    return station;
}

void DestroySpaceStation(SpaceStation* station)
{
    free(station);
}
